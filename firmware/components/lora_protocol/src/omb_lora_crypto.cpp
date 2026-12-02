#include "omb_lora_crypto.h"
#include <string.h>

void omb_lora_build_gcm_iv(uint16_t key_id,
                           uint8_t  chan_flags,
                           uint32_t epoch,
                           uint32_t frame_cnt,
                           uint8_t  out_iv[12]) {
    out_iv[0]  = static_cast<uint8_t>(key_id & 0xFFu);
    out_iv[1]  = static_cast<uint8_t>((key_id >> 8) & 0xFFu);
    out_iv[2]  = chan_flags;
    out_iv[3]  = 0x00u;
    out_iv[4]  = static_cast<uint8_t>(epoch & 0xFFu);
    out_iv[5]  = static_cast<uint8_t>((epoch >> 8) & 0xFFu);
    out_iv[6]  = static_cast<uint8_t>((epoch >> 16) & 0xFFu);
    out_iv[7]  = static_cast<uint8_t>((epoch >> 24) & 0xFFu);
    out_iv[8]  = static_cast<uint8_t>(frame_cnt & 0xFFu);
    out_iv[9]  = static_cast<uint8_t>((frame_cnt >> 8) & 0xFFu);
    out_iv[10] = static_cast<uint8_t>((frame_cnt >> 16) & 0xFFu);
    out_iv[11] = static_cast<uint8_t>((frame_cnt >> 24) & 0xFFu);
}

static inline bool ct_memcmp_eq(const uint8_t* a, const uint8_t* b, size_t n) {
    uint8_t diff = 0;
    for (size_t i = 0; i < n; i++) {
        diff |= static_cast<uint8_t>(a[i] ^ b[i]);
    }
    return diff == 0;
}

#if defined(ESP_PLATFORM) && defined(MBEDTLS_MAJOR_VERSION) && (MBEDTLS_MAJOR_VERSION >= 4)
#include "psa/crypto.h"

static bool psa_hmac_sha256(const uint8_t* key, size_t key_len,
                            const uint8_t* msg, size_t msg_len,
                            uint8_t out[32]) {
    if (psa_crypto_init() != PSA_SUCCESS) return false;
    psa_key_attributes_t attr = PSA_KEY_ATTRIBUTES_INIT;
    psa_set_key_type(&attr, PSA_KEY_TYPE_HMAC);
    psa_set_key_usage_flags(&attr, PSA_KEY_USAGE_SIGN_MESSAGE);
    psa_set_key_algorithm(&attr, PSA_ALG_HMAC(PSA_ALG_SHA_256));

    psa_key_id_t kid = 0;
    psa_status_t st = psa_import_key(&attr, key, key_len, &kid);
    psa_reset_key_attributes(&attr);
    if (st != PSA_SUCCESS) return false;

    size_t mac_len = 0;
    st = psa_mac_compute(kid, PSA_ALG_HMAC(PSA_ALG_SHA_256), msg, msg_len, out, 32, &mac_len);
    psa_destroy_key(kid);
    return (st == PSA_SUCCESS && mac_len == 32);
}

bool omb_aes128_gcm_encrypt(const uint8_t key[16],
                            const uint8_t iv[12],
                            const uint8_t* aad, size_t aad_len,
                            const uint8_t* plaintext, size_t len,
                            uint8_t* ciphertext,
                            uint8_t* out_tag, size_t tag_len) {
    if (!key || !iv || !out_tag || tag_len < 4 || tag_len > 16 || len > 256) return false;
    if (psa_crypto_init() != PSA_SUCCESS) return false;

    psa_algorithm_t alg = PSA_ALG_AEAD_WITH_SHORTENED_TAG(PSA_ALG_GCM, tag_len);
    psa_key_attributes_t attr = PSA_KEY_ATTRIBUTES_INIT;
    psa_set_key_type(&attr, PSA_KEY_TYPE_AES);
    psa_set_key_bits(&attr, 128);
    psa_set_key_usage_flags(&attr, PSA_KEY_USAGE_ENCRYPT);
    psa_set_key_algorithm(&attr, alg);

    psa_key_id_t kid = 0;
    psa_status_t st = psa_import_key(&attr, key, 16, &kid);
    psa_reset_key_attributes(&attr);
    if (st != PSA_SUCCESS) return false;

    uint8_t out_buf[256 + 16] = {};
    size_t out_len = 0;
    st = psa_aead_encrypt(kid, alg, iv, 12,
                          aad, aad_len,
                          plaintext, len,
                          out_buf, sizeof(out_buf), &out_len);
    psa_destroy_key(kid);
    if (st != PSA_SUCCESS || out_len != len + tag_len) return false;
    if (len > 0 && ciphertext) memcpy(ciphertext, out_buf, len);
    memcpy(out_tag, out_buf + len, tag_len);
    return true;
}

bool omb_aes128_gcm_decrypt(const uint8_t key[16],
                            const uint8_t iv[12],
                            const uint8_t* aad, size_t aad_len,
                            const uint8_t* ciphertext, size_t len,
                            const uint8_t* tag, size_t tag_len,
                            uint8_t* plaintext) {
    if (!key || !iv || !tag || tag_len < 4 || tag_len > 16 || len > 256) return false;
    if (psa_crypto_init() != PSA_SUCCESS) return false;

    psa_algorithm_t alg = PSA_ALG_AEAD_WITH_SHORTENED_TAG(PSA_ALG_GCM, tag_len);
    psa_key_attributes_t attr = PSA_KEY_ATTRIBUTES_INIT;
    psa_set_key_type(&attr, PSA_KEY_TYPE_AES);
    psa_set_key_bits(&attr, 128);
    psa_set_key_usage_flags(&attr, PSA_KEY_USAGE_DECRYPT);
    psa_set_key_algorithm(&attr, alg);

    psa_key_id_t kid = 0;
    psa_status_t st = psa_import_key(&attr, key, 16, &kid);
    psa_reset_key_attributes(&attr);
    if (st != PSA_SUCCESS) return false;

    uint8_t in_buf[256 + 16] = {};
    if (len > 0 && ciphertext) memcpy(in_buf, ciphertext, len);
    memcpy(in_buf + len, tag, tag_len);

    size_t out_len = 0;
    st = psa_aead_decrypt(kid, alg, iv, 12,
                          aad, aad_len,
                          in_buf, len + tag_len,
                          plaintext, len, &out_len);
    psa_destroy_key(kid);
    if (st != PSA_SUCCESS || out_len != len) {
        if (plaintext && len > 0) memset(plaintext, 0, len);
        return false;
    }
    return true;
}

bool omb_hkdf_derive_home_device_key(const uint8_t home_master_32b[32],
                                     uint16_t key_id,
                                     uint8_t out_key_16b[16]) {
    if (!home_master_32b || !out_key_16b) return false;
    uint8_t salt[2] = {
        static_cast<uint8_t>(key_id & 0xFFu),
        static_cast<uint8_t>((key_id >> 8) & 0xFFu)
    };
    uint8_t prk[32] = {};
    if (!psa_hmac_sha256(salt, sizeof(salt), home_master_32b, 32, prk)) return false;

    static const uint8_t info_ctr[13] = {
        'o','m','b','-','c','h','3','-','h','o','m','e', 0x01
    };
    uint8_t okm[32] = {};
    bool ok = psa_hmac_sha256(prk, sizeof(prk), info_ctr, sizeof(info_ctr), okm);
    memset(prk, 0, sizeof(prk));
    if (!ok) return false;
    memcpy(out_key_16b, okm, 16);
    memset(okm, 0, sizeof(okm));
    return true;
}

bool omb_hkdf_derive_ecdh_wrap_key(const uint8_t shared_32b[32],
                                   uint16_t group_id,
                                   uint8_t out_wrap_key_16b[16]) {
    if (!shared_32b || !out_wrap_key_16b) return false;
    uint8_t salt[2] = {
        static_cast<uint8_t>(group_id & 0xFFu),
        static_cast<uint8_t>((group_id >> 8) & 0xFFu)
    };
    uint8_t prk[32] = {};
    if (!psa_hmac_sha256(salt, sizeof(salt), shared_32b, 32, prk)) return false;

    static const uint8_t info_ctr[13] = {
        'o','m','b','-','c','h','1','-','e','c','d','h', 0x01
    };
    uint8_t okm[32] = {};
    bool ok = psa_hmac_sha256(prk, sizeof(prk), info_ctr, sizeof(info_ctr), okm);
    memset(prk, 0, sizeof(prk));
    if (!ok) return false;
    memcpy(out_wrap_key_16b, okm, 16);
    memset(okm, 0, sizeof(okm));
    return true;
}

bool omb_x25519_public_from_private(const uint8_t priv_32b[32], uint8_t out_pub_32b[32]) {
    if (!priv_32b || !out_pub_32b) return false;
    if (psa_crypto_init() != PSA_SUCCESS) return false;

    psa_key_attributes_t attr = PSA_KEY_ATTRIBUTES_INIT;
    psa_set_key_type(&attr, PSA_KEY_TYPE_ECC_KEY_PAIR(PSA_ECC_FAMILY_MONTGOMERY));
    psa_set_key_bits(&attr, 255);
    psa_set_key_usage_flags(&attr, PSA_KEY_USAGE_DERIVE | PSA_KEY_USAGE_EXPORT);
    psa_set_key_algorithm(&attr, PSA_ALG_ECDH);

    psa_key_id_t kid = 0;
    psa_status_t st = psa_import_key(&attr, priv_32b, 32, &kid);
    psa_reset_key_attributes(&attr);
    if (st != PSA_SUCCESS) return false;

    size_t pub_len = 0;
    st = psa_export_public_key(kid, out_pub_32b, 32, &pub_len);
    psa_destroy_key(kid);
    return (st == PSA_SUCCESS && pub_len == 32);
}

bool omb_x25519_keygen(uint8_t out_priv_32b[32], uint8_t out_pub_32b[32]) {
    if (!out_priv_32b || !out_pub_32b) return false;
    if (psa_crypto_init() != PSA_SUCCESS) return false;

    psa_key_attributes_t attr = PSA_KEY_ATTRIBUTES_INIT;
    psa_set_key_type(&attr, PSA_KEY_TYPE_ECC_KEY_PAIR(PSA_ECC_FAMILY_MONTGOMERY));
    psa_set_key_bits(&attr, 255);
    psa_set_key_usage_flags(&attr, PSA_KEY_USAGE_DERIVE | PSA_KEY_USAGE_EXPORT);
    psa_set_key_algorithm(&attr, PSA_ALG_ECDH);

    psa_key_id_t kid = 0;
    psa_status_t st = psa_generate_key(&attr, &kid);
    psa_reset_key_attributes(&attr);
    if (st != PSA_SUCCESS) return false;

    size_t priv_len = 0, pub_len = 0;
    st = psa_export_key(kid, out_priv_32b, 32, &priv_len);
    if (st == PSA_SUCCESS) {
        st = psa_export_public_key(kid, out_pub_32b, 32, &pub_len);
    }
    psa_destroy_key(kid);
    return (st == PSA_SUCCESS && priv_len == 32 && pub_len == 32);
}

bool omb_x25519_shared_secret(const uint8_t my_priv_32b[32],
                              const uint8_t peer_pub_32b[32],
                              uint8_t out_shared_32b[32]) {
    if (!my_priv_32b || !peer_pub_32b || !out_shared_32b) return false;
    if (psa_crypto_init() != PSA_SUCCESS) return false;

    psa_key_attributes_t attr = PSA_KEY_ATTRIBUTES_INIT;
    psa_set_key_type(&attr, PSA_KEY_TYPE_ECC_KEY_PAIR(PSA_ECC_FAMILY_MONTGOMERY));
    psa_set_key_bits(&attr, 255);
    psa_set_key_usage_flags(&attr, PSA_KEY_USAGE_DERIVE);
    psa_set_key_algorithm(&attr, PSA_ALG_ECDH);

    psa_key_id_t kid = 0;
    psa_status_t st = psa_import_key(&attr, my_priv_32b, 32, &kid);
    psa_reset_key_attributes(&attr);
    if (st != PSA_SUCCESS) return false;

    size_t out_len = 0;
    st = psa_raw_key_agreement(PSA_ALG_ECDH, kid, peer_pub_32b, 32, out_shared_32b, 32, &out_len);
    psa_destroy_key(kid);
    return (st == PSA_SUCCESS && out_len == 32);
}

#elif defined(ESP_PLATFORM)
#include "mbedtls/gcm.h"
#include "mbedtls/md.h"

bool omb_aes128_gcm_encrypt(const uint8_t key[16],
                            const uint8_t iv[12],
                            const uint8_t* aad, size_t aad_len,
                            const uint8_t* plaintext, size_t len,
                            uint8_t* ciphertext,
                            uint8_t* out_tag, size_t tag_len) {
    if (!key || !iv || !out_tag || tag_len < 4 || tag_len > 16) return false;
    mbedtls_gcm_context gcm;
    mbedtls_gcm_init(&gcm);
    uint8_t full_tag[16] = {};
    int rc = mbedtls_gcm_setkey(&gcm, MBEDTLS_CIPHER_ID_AES, key, 128);
    if (rc == 0) {
        rc = mbedtls_gcm_crypt_and_tag(&gcm, MBEDTLS_GCM_ENCRYPT,
                                       len, iv, 12, aad, aad_len,
                                       plaintext, ciphertext,
                                       16, full_tag);
    }
    mbedtls_gcm_free(&gcm);
    if (rc != 0) return false;
    memcpy(out_tag, full_tag, tag_len);
    return true;
}

bool omb_aes128_gcm_decrypt(const uint8_t key[16],
                            const uint8_t iv[12],
                            const uint8_t* aad, size_t aad_len,
                            const uint8_t* ciphertext, size_t len,
                            const uint8_t* tag, size_t tag_len,
                            uint8_t* plaintext) {
    if (!key || !iv || !tag || tag_len < 4 || tag_len > 16) return false;
    mbedtls_gcm_context gcm;
    mbedtls_gcm_init(&gcm);
    uint8_t computed_tag[16] = {};
    int rc = mbedtls_gcm_setkey(&gcm, MBEDTLS_CIPHER_ID_AES, key, 128);
    if (rc == 0) {
        rc = mbedtls_gcm_crypt_and_tag(&gcm, MBEDTLS_GCM_DECRYPT,
                                       len, iv, 12, aad, aad_len,
                                       ciphertext, plaintext,
                                       16, computed_tag);
    }
    mbedtls_gcm_free(&gcm);
    if (rc != 0) return false;
    if (!ct_memcmp_eq(computed_tag, tag, tag_len)) {
        if (plaintext && len > 0) memset(plaintext, 0, len);
        return false;
    }
    return true;
}

bool omb_hkdf_derive_home_device_key(const uint8_t home_master_32b[32],
                                     uint16_t key_id,
                                     uint8_t out_key_16b[16]) {
    if (!home_master_32b || !out_key_16b) return false;
    const mbedtls_md_info_t* md = mbedtls_md_info_from_type(MBEDTLS_MD_SHA256);
    if (!md) return false;

    uint8_t salt[2] = {
        static_cast<uint8_t>(key_id & 0xFFu),
        static_cast<uint8_t>((key_id >> 8) & 0xFFu)
    };
    uint8_t prk[32] = {};
    if (mbedtls_md_hmac(md, salt, sizeof(salt), home_master_32b, 32, prk) != 0) {
        return false;
    }
    // HKDF-Expand(PRK, "omb-ch3-home" || 0x01)
    static const uint8_t info_ctr[13] = {
        'o','m','b','-','c','h','3','-','h','o','m','e', 0x01
    };
    uint8_t okm[32] = {};
    int rc = mbedtls_md_hmac(md, prk, sizeof(prk), info_ctr, sizeof(info_ctr), okm);
    memset(prk, 0, sizeof(prk));
    if (rc != 0) return false;
    memcpy(out_key_16b, okm, 16);
    memset(okm, 0, sizeof(okm));
    return true;
}

#else
// =============================================================================
// Portable Host Implementation (FIPS-197 AES-128, NIST SP 800-38D GCM,
// FIPS-180-4 SHA-256, RFC 2104 HMAC-SHA256, RFC 5869 HKDF-SHA256)
// Allows native host-compiled Virtual-SX1262-Ether tests with zero dependencies.
// =============================================================================

static const uint8_t AES_SBOX[256] = {
    0x63,0x7c,0x77,0x7b,0xf2,0x6b,0x6f,0xc5,0x30,0x01,0x67,0x2b,0xfe,0xd7,0xab,0x76,
    0xca,0x82,0xc9,0x7d,0xfa,0x59,0x47,0xf0,0xad,0xd4,0xa2,0xaf,0x9c,0xa4,0x72,0xc0,
    0xb7,0xfd,0x93,0x26,0x36,0x3f,0xf7,0xcc,0x34,0xa5,0xe5,0xf1,0x71,0xd8,0x31,0x15,
    0x04,0xc7,0x23,0xc3,0x18,0x96,0x05,0x9a,0x07,0x12,0x80,0xe2,0xeb,0x27,0xb2,0x75,
    0x09,0x83,0x2c,0x1a,0x1b,0x6e,0x5a,0xa0,0x52,0x3b,0xd6,0xb3,0x29,0xe3,0x2f,0x84,
    0x53,0xd1,0x00,0xed,0x20,0xfc,0xb1,0x5b,0x6a,0xcb,0xbe,0x39,0x4a,0x4c,0x58,0xcf,
    0xd0,0xef,0xaa,0xfb,0x43,0x4d,0x33,0x85,0x45,0xf9,0x02,0x7f,0x50,0x3c,0x9f,0xa8,
    0x51,0xa3,0x40,0x8f,0x92,0x9d,0x38,0xf5,0xbc,0xb6,0xda,0x21,0x10,0xff,0xf3,0xd2,
    0xcd,0x0c,0x13,0xec,0x5f,0x97,0x44,0x17,0xc4,0xa7,0x7e,0x3d,0x64,0x5d,0x19,0x73,
    0x60,0x81,0x4f,0xdc,0x22,0x2a,0x90,0x88,0x46,0xee,0xb8,0x14,0xde,0x5e,0x0b,0xdb,
    0xe0,0x32,0x3a,0x0a,0x49,0x06,0x24,0x5c,0xc2,0xd3,0xac,0x62,0x91,0x95,0xe4,0x79,
    0xe7,0xc8,0x37,0x6d,0x8d,0xd5,0x4e,0xa9,0x6c,0x56,0xf4,0xea,0x65,0x7a,0xae,0x08,
    0xba,0x78,0x25,0x2e,0x1c,0xa6,0xb4,0xc6,0xe8,0xdd,0x74,0x1f,0x4b,0xbd,0x8b,0x8a,
    0x70,0x3e,0xb5,0x66,0x48,0x03,0xf6,0x0e,0x61,0x35,0x57,0xb9,0x86,0xc1,0x1d,0x9e,
    0xe1,0xf8,0x98,0x11,0x69,0xd9,0x8e,0x94,0x9b,0x1e,0x87,0xe9,0xce,0x55,0x28,0xdf,
    0x8c,0xa1,0x89,0x0d,0xbf,0xe6,0x42,0x68,0x41,0x99,0x2d,0x0f,0xb0,0x54,0xbb,0x16
};

static const uint8_t AES_RCON[10] = {
    0x01,0x02,0x04,0x08,0x10,0x20,0x40,0x80,0x1b,0x36
};

static inline uint8_t gf_xtime(uint8_t x) {
    return static_cast<uint8_t>((x << 1) ^ ((x & 0x80u) ? 0x1bu : 0x00u));
}

static void aes128_key_expand(const uint8_t key[16], uint8_t rk[176]) {
    memcpy(rk, key, 16);
    for (int i = 4; i < 44; i++) {
        uint8_t t[4];
        memcpy(t, rk + (i - 1) * 4, 4);
        if ((i % 4) == 0) {
            uint8_t tmp = t[0];
            t[0] = AES_SBOX[t[1]] ^ AES_RCON[(i / 4) - 1];
            t[1] = AES_SBOX[t[2]];
            t[2] = AES_SBOX[t[3]];
            t[3] = AES_SBOX[tmp];
        }
        for (int j = 0; j < 4; j++) {
            rk[i * 4 + j] = rk[(i - 4) * 4 + j] ^ t[j];
        }
    }
}

static void aes128_encrypt_block(const uint8_t rk[176], const uint8_t in[16], uint8_t out[16]) {
    uint8_t s[16];
    for (int i = 0; i < 16; i++) s[i] = in[i] ^ rk[i];

    for (int r = 1; r <= 10; r++) {
        // SubBytes
        for (int i = 0; i < 16; i++) s[i] = AES_SBOX[s[i]];
        // ShiftRows
        uint8_t t;
        t = s[1];  s[1]  = s[5];  s[5]  = s[9];  s[9]  = s[13]; s[13] = t;
        t = s[2];  s[2]  = s[10]; s[10] = t;
        t = s[6];  s[6]  = s[14]; s[14] = t;
        t = s[15]; s[15] = s[11]; s[11] = s[7];  s[7]  = s[3];  s[3]  = t;
        // MixColumns (rounds 1..9)
        if (r < 10) {
            for (int c = 0; c < 4; c++) {
                uint8_t* col = s + c * 4;
                uint8_t a0 = col[0], a1 = col[1], a2 = col[2], a3 = col[3];
                uint8_t xr = a0 ^ a1 ^ a2 ^ a3;
                col[0] ^= xr ^ gf_xtime(a0 ^ a1);
                col[1] ^= xr ^ gf_xtime(a1 ^ a2);
                col[2] ^= xr ^ gf_xtime(a2 ^ a3);
                col[3] ^= xr ^ gf_xtime(a3 ^ a0);
            }
        }
        // AddRoundKey
        const uint8_t* rkey = rk + r * 16;
        for (int i = 0; i < 16; i++) s[i] ^= rkey[i];
    }
    memcpy(out, s, 16);
}

static void gcm_gf_mul(const uint8_t X[16], const uint8_t Y[16], uint8_t Z[16]) {
    uint8_t V[16];
    memcpy(V, Y, 16);
    memset(Z, 0, 16);
    for (int i = 0; i < 128; i++) {
        if ((X[i >> 3] >> (7 - (i & 7))) & 1u) {
            for (int j = 0; j < 16; j++) Z[j] ^= V[j];
        }
        bool lsb = (V[15] & 1u) != 0;
        for (int j = 15; j > 0; j--) {
            V[j] = static_cast<uint8_t>((V[j] >> 1) | ((V[j - 1] & 1u) << 7));
        }
        V[0] >>= 1;
        if (lsb) V[0] ^= 0xE1u;
    }
}

static void gcm_ghash_update(const uint8_t H[16], uint8_t Y[16], const uint8_t* data, size_t len) {
    uint8_t blk[16];
    size_t off = 0;
    while (off < len) {
        size_t chunk = (len - off >= 16) ? 16 : (len - off);
        memset(blk, 0, 16);
        memcpy(blk, data + off, chunk);
        for (int i = 0; i < 16; i++) Y[i] ^= blk[i];
        uint8_t Z[16];
        gcm_gf_mul(Y, H, Z);
        memcpy(Y, Z, 16);
        off += chunk;
    }
}

static void put_be64(uint8_t out[8], uint64_t v) {
    for (int i = 7; i >= 0; i--) {
        out[i] = static_cast<uint8_t>(v & 0xFFu);
        v >>= 8;
    }
}

static void gcm_inc32(uint8_t cb[16]) {
    uint32_t c = (static_cast<uint32_t>(cb[12]) << 24) |
                 (static_cast<uint32_t>(cb[13]) << 16) |
                 (static_cast<uint32_t>(cb[14]) << 8)  |
                 static_cast<uint32_t>(cb[15]);
    c++;
    cb[12] = static_cast<uint8_t>((c >> 24) & 0xFFu);
    cb[13] = static_cast<uint8_t>((c >> 16) & 0xFFu);
    cb[14] = static_cast<uint8_t>((c >> 8) & 0xFFu);
    cb[15] = static_cast<uint8_t>(c & 0xFFu);
}

static void gcm_compute_tag(const uint8_t rk[176],
                            const uint8_t H[16],
                            const uint8_t J0[16],
                            const uint8_t* aad, size_t aad_len,
                            const uint8_t* ct, size_t ct_len,
                            uint8_t out_tag[16]) {
    uint8_t S[16] = {};
    if (aad && aad_len > 0) gcm_ghash_update(H, S, aad, aad_len);
    if (ct && ct_len > 0)   gcm_ghash_update(H, S, ct, ct_len);

    uint8_t len_blk[16];
    put_be64(len_blk, static_cast<uint64_t>(aad_len) * 8u);
    put_be64(len_blk + 8, static_cast<uint64_t>(ct_len) * 8u);
    gcm_ghash_update(H, S, len_blk, 16);

    uint8_t mask[16];
    aes128_encrypt_block(rk, J0, mask);
    for (int i = 0; i < 16; i++) out_tag[i] = S[i] ^ mask[i];
}

static void gcm_ctr_crypt(const uint8_t rk[176], const uint8_t J0[16],
                          const uint8_t* in, uint8_t* out, size_t len) {
    uint8_t cb[16];
    memcpy(cb, J0, 16);
    size_t off = 0;
    while (off < len) {
        gcm_inc32(cb);
        uint8_t ks[16];
        aes128_encrypt_block(rk, cb, ks);
        size_t chunk = (len - off >= 16) ? 16 : (len - off);
        for (size_t i = 0; i < chunk; i++) out[off + i] = in[off + i] ^ ks[i];
        off += chunk;
    }
}

bool omb_aes128_gcm_encrypt(const uint8_t key[16],
                            const uint8_t iv[12],
                            const uint8_t* aad, size_t aad_len,
                            const uint8_t* plaintext, size_t len,
                            uint8_t* ciphertext,
                            uint8_t* out_tag, size_t tag_len) {
    if (!key || !iv || !out_tag || tag_len < 4 || tag_len > 16) return false;
    uint8_t rk[176];
    aes128_key_expand(key, rk);

    uint8_t zero[16] = {};
    uint8_t H[16];
    aes128_encrypt_block(rk, zero, H);

    uint8_t J0[16] = {};
    memcpy(J0, iv, 12);
    J0[15] = 0x01u;

    if (len > 0) gcm_ctr_crypt(rk, J0, plaintext, ciphertext, len);
    uint8_t full_tag[16];
    gcm_compute_tag(rk, H, J0, aad, aad_len, ciphertext, len, full_tag);
    memcpy(out_tag, full_tag, tag_len);
    return true;
}

bool omb_aes128_gcm_decrypt(const uint8_t key[16],
                            const uint8_t iv[12],
                            const uint8_t* aad, size_t aad_len,
                            const uint8_t* ciphertext, size_t len,
                            const uint8_t* tag, size_t tag_len,
                            uint8_t* plaintext) {
    if (!key || !iv || !tag || tag_len < 4 || tag_len > 16) return false;
    uint8_t rk[176];
    aes128_key_expand(key, rk);

    uint8_t zero[16] = {};
    uint8_t H[16];
    aes128_encrypt_block(rk, zero, H);

    uint8_t J0[16] = {};
    memcpy(J0, iv, 12);
    J0[15] = 0x01u;

    uint8_t full_tag[16];
    gcm_compute_tag(rk, H, J0, aad, aad_len, ciphertext, len, full_tag);
    if (!ct_memcmp_eq(full_tag, tag, tag_len)) {
        if (plaintext && len > 0) memset(plaintext, 0, len);
        return false;
    }
    if (len > 0) gcm_ctr_crypt(rk, J0, ciphertext, plaintext, len);
    return true;
}

// --- FIPS-180-4 SHA-256 + RFC 2104 HMAC-SHA256 + RFC 5869 HKDF-SHA256 ---
static const uint32_t SHA256_K[64] = {
    0x428a2f98u,0x71374491u,0xb5c0fbcfu,0xe9b5dba5u,0x3956c25bu,0x59f111f1u,0x923f82a4u,0xab1c5ed5u,
    0xd807aa98u,0x12835b01u,0x243185beu,0x550c7dc3u,0x72be5d74u,0x80deb1feu,0x9bdc06a7u,0xc19bf174u,
    0xe49b69c1u,0xefbe4786u,0x0fc19dc6u,0x240ca1ccu,0x2de92c6fu,0x4a7484aau,0x5cb0a9dcu,0x76f988dau,
    0x983e5152u,0xa831c66du,0xb00327c8u,0xbf597fc7u,0xc6e00bf3u,0xd5a79147u,0x06ca6351u,0x14292967u,
    0x27b70a85u,0x2e1b2138u,0x4d2c6dfcu,0x53380d13u,0x650a7354u,0x766a0abbu,0x81c2c92eu,0x92722c85u,
    0xa2bfe8a1u,0xa81a664bu,0xc24b8b70u,0xc76c51a3u,0xd192e819u,0xd6990624u,0xf40e3585u,0x106aa070u,
    0x19a4c116u,0x1e376c08u,0x2748774cu,0x34b0bcb5u,0x391c0cb3u,0x4ed8aa4au,0x5b9cca4fu,0x682e6ff3u,
    0x748f82eeu,0x78a5636fu,0x84c87814u,0x8cc70208u,0x90befffau,0xa4506cebu,0xbef9a3f7u,0xc67178f2u
};

static inline uint32_t rotr32(uint32_t x, uint32_t n) { return (x >> n) | (x << (32u - n)); }

struct Sha256Ctx {
    uint32_t h[8];
    uint8_t  buf[64];
    size_t   buf_len;
    uint64_t total_bits;
};

static void sha256_compress(Sha256Ctx* c, const uint8_t blk[64]) {
    uint32_t w[64];
    for (int i = 0; i < 16; i++) {
        w[i] = (static_cast<uint32_t>(blk[i * 4]) << 24) |
               (static_cast<uint32_t>(blk[i * 4 + 1]) << 16) |
               (static_cast<uint32_t>(blk[i * 4 + 2]) << 8) |
               static_cast<uint32_t>(blk[i * 4 + 3]);
    }
    for (int i = 16; i < 64; i++) {
        uint32_t s0 = rotr32(w[i - 15], 7) ^ rotr32(w[i - 15], 18) ^ (w[i - 15] >> 3);
        uint32_t s1 = rotr32(w[i - 2], 17) ^ rotr32(w[i - 2], 19) ^ (w[i - 2] >> 10);
        w[i] = w[i - 16] + s0 + w[i - 7] + s1;
    }
    uint32_t a=c->h[0], b=c->h[1], cc=c->h[2], d=c->h[3];
    uint32_t e=c->h[4], f=c->h[5], g=c->h[6], h=c->h[7];
    for (int i = 0; i < 64; i++) {
        uint32_t S1 = rotr32(e, 6) ^ rotr32(e, 11) ^ rotr32(e, 25);
        uint32_t ch = (e & f) ^ ((~e) & g);
        uint32_t t1 = h + S1 + ch + SHA256_K[i] + w[i];
        uint32_t S0 = rotr32(a, 2) ^ rotr32(a, 13) ^ rotr32(a, 22);
        uint32_t maj = (a & b) ^ (a & cc) ^ (b & cc);
        uint32_t t2 = S0 + maj;
        h = g; g = f; f = e; e = d + t1;
        d = cc; cc = b; b = a; a = t1 + t2;
    }
    c->h[0]+=a; c->h[1]+=b; c->h[2]+=cc; c->h[3]+=d;
    c->h[4]+=e; c->h[5]+=f; c->h[6]+=g;  c->h[7]+=h;
}

static void sha256_init(Sha256Ctx* c) {
    c->h[0]=0x6a09e667u; c->h[1]=0xbb67ae85u; c->h[2]=0x3c6ef372u; c->h[3]=0xa54ff53au;
    c->h[4]=0x510e527fu; c->h[5]=0x9b05688cu; c->h[6]=0x1f83d9abu; c->h[7]=0x5be0cd19u;
    c->buf_len = 0;
    c->total_bits = 0;
}

static void sha256_update(Sha256Ctx* c, const uint8_t* data, size_t len) {
    c->total_bits += static_cast<uint64_t>(len) * 8u;
    while (len > 0) {
        size_t take = 64 - c->buf_len;
        if (take > len) take = len;
        memcpy(c->buf + c->buf_len, data, take);
        c->buf_len += take;
        data += take;
        len -= take;
        if (c->buf_len == 64) {
            sha256_compress(c, c->buf);
            c->buf_len = 0;
        }
    }
}

static void sha256_final(Sha256Ctx* c, uint8_t out[32]) {
    uint64_t bits = c->total_bits;
    uint8_t pad = 0x80u;
    sha256_update(c, &pad, 1);
    uint8_t zero = 0x00u;
    while (c->buf_len != 56) sha256_update(c, &zero, 1);
    uint8_t len_be[8];
    put_be64(len_be, bits);
    sha256_update(c, len_be, 8);
    for (int i = 0; i < 8; i++) {
        out[i * 4]     = static_cast<uint8_t>((c->h[i] >> 24) & 0xFFu);
        out[i * 4 + 1] = static_cast<uint8_t>((c->h[i] >> 16) & 0xFFu);
        out[i * 4 + 2] = static_cast<uint8_t>((c->h[i] >> 8) & 0xFFu);
        out[i * 4 + 3] = static_cast<uint8_t>(c->h[i] & 0xFFu);
    }
}

static void hmac_sha256(const uint8_t* key, size_t key_len,
                        const uint8_t* msg, size_t msg_len,
                        uint8_t out[32]) {
    uint8_t k_blk[64] = {};
    if (key_len > 64) {
        Sha256Ctx hc;
        sha256_init(&hc);
        sha256_update(&hc, key, key_len);
        sha256_final(&hc, k_blk);
    } else {
        memcpy(k_blk, key, key_len);
    }
    uint8_t ipad[64], opad[64];
    for (int i = 0; i < 64; i++) {
        ipad[i] = k_blk[i] ^ 0x36u;
        opad[i] = k_blk[i] ^ 0x5cu;
    }
    uint8_t inner[32];
    Sha256Ctx ic;
    sha256_init(&ic);
    sha256_update(&ic, ipad, 64);
    sha256_update(&ic, msg, msg_len);
    sha256_final(&ic, inner);

    Sha256Ctx oc;
    sha256_init(&oc);
    sha256_update(&oc, opad, 64);
    sha256_update(&oc, inner, 32);
    sha256_final(&oc, out);
}

bool omb_hkdf_derive_home_device_key(const uint8_t home_master_32b[32],
                                     uint16_t key_id,
                                     uint8_t out_key_16b[16]) {
    if (!home_master_32b || !out_key_16b) return false;
    uint8_t salt[2] = {
        static_cast<uint8_t>(key_id & 0xFFu),
        static_cast<uint8_t>((key_id >> 8) & 0xFFu)
    };
    uint8_t prk[32];
    hmac_sha256(salt, sizeof(salt), home_master_32b, 32, prk);

    static const uint8_t info_ctr[13] = {
        'o','m','b','-','c','h','3','-','h','o','m','e', 0x01
    };
    uint8_t okm[32];
    hmac_sha256(prk, sizeof(prk), info_ctr, sizeof(info_ctr), okm);
    memcpy(out_key_16b, okm, 16);
    memset(prk, 0, sizeof(prk));
    memset(okm, 0, sizeof(okm));
    return true;
}

bool omb_hkdf_derive_ecdh_wrap_key(const uint8_t shared_32b[32],
                                   uint16_t group_id,
                                   uint8_t out_wrap_key_16b[16]) {
    if (!shared_32b || !out_wrap_key_16b) return false;
    uint8_t salt[2] = {
        static_cast<uint8_t>(group_id & 0xFFu),
        static_cast<uint8_t>((group_id >> 8) & 0xFFu)
    };
    uint8_t prk[32];
    hmac_sha256(salt, sizeof(salt), shared_32b, 32, prk);

    static const uint8_t info_ctr[13] = {
        'o','m','b','-','c','h','1','-','e','c','d','h', 0x01
    };
    uint8_t okm[32];
    hmac_sha256(prk, sizeof(prk), info_ctr, sizeof(info_ctr), okm);
    memcpy(out_wrap_key_16b, okm, 16);
    memset(prk, 0, sizeof(prk));
    memset(okm, 0, sizeof(okm));
    return true;
}

// =============================================================================
// Portable RFC 7748 X25519 Montgomery Ladder (Host Tests, mod 2^255 - 19)
// =============================================================================
using gf25519 = int64_t[16];

static void gf_set(gf25519 o, const uint8_t in[32]) {
    for (int i = 0; i < 16; i++) {
        o[i] = static_cast<int64_t>(in[2 * i]) + (static_cast<int64_t>(in[2 * i + 1]) << 8);
    }
    o[15] &= 0x7FFF;
}

static void gf_car(gf25519 o) {
    for (int i = 0; i < 16; i++) {
        o[i] += (1LL << 16);
        int64_t c = o[i] >> 16;
        o[(i + 1) * (i < 15)] += c - 1 + 37 * (c - 1) * (i == 15);
        o[i] -= c << 16;
    }
}

static void gf_sel(gf25519 p, gf25519 q, int b) {
    int64_t c = ~(static_cast<int64_t>(b) - 1);
    for (int i = 0; i < 16; i++) {
        int64_t t = c & (p[i] ^ q[i]);
        p[i] ^= t;
        q[i] ^= t;
    }
}

static void gf_pack(uint8_t o[32], const gf25519 n) {
    gf25519 t, m;
    for (int i = 0; i < 16; i++) t[i] = n[i];
    gf_car(t); gf_car(t); gf_car(t);
    for (int j = 0; j < 2; j++) {
        m[0] = t[0] - 0xFFED;
        for (int i = 1; i < 15; i++) {
            m[i] = t[i] - 0xFFFF - ((m[i - 1] >> 16) & 1);
            m[i - 1] &= 0xFFFF;
        }
        m[15] = t[15] - 0x7FFF - ((m[14] >> 16) & 1);
        int b = static_cast<int>((m[15] >> 16) & 1);
        m[14] &= 0xFFFF;
        gf_sel(t, m, 1 - b);
    }
    for (int i = 0; i < 16; i++) {
        o[2 * i]     = static_cast<uint8_t>(t[i] & 0xFF);
        o[2 * i + 1] = static_cast<uint8_t>((t[i] >> 8) & 0xFF);
    }
}

static void gf_add(gf25519 o, const gf25519 a, const gf25519 b) {
    for (int i = 0; i < 16; i++) o[i] = a[i] + b[i];
}
static void gf_sub(gf25519 o, const gf25519 a, const gf25519 b) {
    for (int i = 0; i < 16; i++) o[i] = a[i] - b[i];
}
static void gf_mul(gf25519 o, const gf25519 a, const gf25519 b) {
    int64_t t[31] = {};
    for (int i = 0; i < 16; i++)
        for (int j = 0; j < 16; j++)
            t[i + j] += a[i] * b[j];
    for (int i = 0; i < 15; i++) t[i] += 38 * t[i + 16];
    for (int i = 0; i < 16; i++) o[i] = t[i];
    gf_car(o); gf_car(o);
}
static void gf_sqr(gf25519 o, const gf25519 a) { gf_mul(o, a, a); }
static void gf_inv(gf25519 o, const gf25519 i) {
    gf25519 c;
    for (int a = 0; a < 16; a++) c[a] = i[a];
    for (int a = 253; a >= 0; a--) {
        gf_sqr(c, c);
        if (a != 2 && a != 4) gf_mul(c, c, i);
    }
    for (int a = 0; a < 16; a++) o[a] = c[a];
}

static void x25519_scalarmult(uint8_t out[32], const uint8_t scalar[32], const uint8_t point[32]) {
    uint8_t z[32];
    memcpy(z, scalar, 32);
    z[0]  &= 248;
    z[31] &= 127;
    z[31] |= 64;

    gf25519 x, a = {1}, b, c = {0}, d = {1}, e, f;
    gf25519 a24 = {0xDB41, 1};
    gf_set(x, point);
    for (int i = 0; i < 16; i++) b[i] = x[i];

    for (int i = 254; i >= 0; i--) {
        int r = (z[i >> 3] >> (i & 7)) & 1;
        gf_sel(a, b, r); gf_sel(c, d, r);
        gf_add(e, a, c); gf_sub(a, a, c);
        gf_add(c, b, d); gf_sub(b, b, d);
        gf_sqr(d, e);    gf_sqr(f, a);
        gf_mul(a, c, a); gf_mul(c, b, e);
        gf_add(e, a, c); gf_sub(a, a, c);
        gf_sqr(b, a);    gf_sub(c, d, f);
        gf_mul(a, c, a24); gf_add(a, a, d);
        gf_mul(c, c, a); gf_mul(a, d, f);
        gf_mul(d, b, x); gf_sqr(b, e);
        gf_sel(a, b, r); gf_sel(c, d, r);
    }
    gf_inv(c, c);
    gf_mul(a, a, c);
    gf_pack(out, a);
}

bool omb_x25519_public_from_private(const uint8_t priv_32b[32], uint8_t out_pub_32b[32]) {
    if (!priv_32b || !out_pub_32b) return false;
    static const uint8_t basepoint[32] = {9};
    x25519_scalarmult(out_pub_32b, priv_32b, basepoint);
    return true;
}

bool omb_x25519_keygen(uint8_t out_priv_32b[32], uint8_t out_pub_32b[32]) {
    if (!out_priv_32b || !out_pub_32b) return false;
    static uint32_t s_seed = 0x9E3779B9u;
    for (int i = 0; i < 32; i++) {
        s_seed = s_seed * 1664525u + 1013904223u;
        out_priv_32b[i] = static_cast<uint8_t>((s_seed >> 24) & 0xFFu);
    }
    return omb_x25519_public_from_private(out_priv_32b, out_pub_32b);
}

bool omb_x25519_shared_secret(const uint8_t my_priv_32b[32],
                              const uint8_t peer_pub_32b[32],
                              uint8_t out_shared_32b[32]) {
    if (!my_priv_32b || !peer_pub_32b || !out_shared_32b) return false;
    x25519_scalarmult(out_shared_32b, my_priv_32b, peer_pub_32b);
    uint8_t nonzero = 0;
    for (int i = 0; i < 32; i++) nonzero |= out_shared_32b[i];
    return nonzero != 0;
}
#endif
