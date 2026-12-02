#pragma once

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// Build deterministic 12-byte AES-128-GCM IV binding key_id + chan_flags (incl. dir) + frame_cnt
void omb_lora_build_gcm_iv(uint16_t key_id,
                           uint8_t  chan_flags,
                           uint32_t epoch,
                           uint32_t frame_cnt,
                           uint8_t  out_iv[12]);

// AES-128-GCM Authenticated Encryption (outputs truncated tag_len bytes, e.g. 4 B)
bool omb_aes128_gcm_encrypt(const uint8_t key[16],
                            const uint8_t iv[12],
                            const uint8_t* aad, size_t aad_len,
                            const uint8_t* plaintext, size_t len,
                            uint8_t* ciphertext,
                            uint8_t* out_tag, size_t tag_len);

// AES-128-GCM Authenticated Decryption (constant-time tag verification over tag_len bytes)
bool omb_aes128_gcm_decrypt(const uint8_t key[16],
                            const uint8_t iv[12],
                            const uint8_t* aad, size_t aad_len,
                            const uint8_t* ciphertext, size_t len,
                            const uint8_t* tag, size_t tag_len,
                            uint8_t* plaintext);

// HKDF-SHA256 Per-Device Home Key Derivation:
// K_dev_home = HKDF-SHA256(ikm=home_master_32b, salt=key_id_le[2], info="omb-ch3-home")[0..15]
bool omb_hkdf_derive_home_device_key(const uint8_t home_master_32b[32],
                                     uint16_t key_id,
                                     uint8_t out_key_16b[16]);

// RFC 7748 X25519 Ephemeral Keypair & ECDH Shared Secret (CH1 Zero-Touch Group Join)
bool omb_x25519_public_from_private(const uint8_t priv_32b[32], uint8_t out_pub_32b[32]);
bool omb_x25519_keygen(uint8_t out_priv_32b[32], uint8_t out_pub_32b[32]);
bool omb_x25519_shared_secret(const uint8_t my_priv_32b[32],
                              const uint8_t peer_pub_32b[32],
                              uint8_t out_shared_32b[32]);

// Derive 16-byte AES-128-GCM wrap key from X25519 shared secret + group_id
bool omb_hkdf_derive_ecdh_wrap_key(const uint8_t shared_32b[32],
                                   uint16_t group_id,
                                   uint8_t out_wrap_key_16b[16]);

#ifdef __cplusplus
}
#endif
