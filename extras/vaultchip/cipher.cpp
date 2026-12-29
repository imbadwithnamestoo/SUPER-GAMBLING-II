#include "cipher.h"
#include <stdexcept>

const std::string VaultChip::BASE64_CHARS =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "abcdefghijklmnopqrstuvwxyz"
    "0123456789+/";

uint8_t VaultChip::nextKeystream(uint32_t& state) {
    state ^= state << 13;
    state ^= state >> 17;
    state ^= state << 5;
    state = state * 2654435761u + 0x9E3779B9u;
    return static_cast<uint8_t>((state >> 16) & 0xFF);
}

std::vector<uint8_t> VaultChip::buildSBox(const std::string& key) {
    std::vector<uint8_t> sbox(256);
    for (int i = 0; i < 256; ++i) sbox[i] = static_cast<uint8_t>(i);

    uint32_t seed = 0x12345678u;
    for (size_t i = 0; i < key.size(); ++i) {
        seed = seed * 31u + static_cast<uint8_t>(key[i]) + 0x7F4A7C15u;
        seed ^= (seed >> 11);
    }
    if (key.empty()) seed = 0xDEADBEEF;

    for (int pass = 0; pass < 4; ++pass) {
        for (int i = 255; i > 0; --i) {
            uint32_t r = seed;
            r ^= r << 13; r ^= r >> 17; r ^= r << 5;
            seed = r;
            int j = r % (i + 1);
            std::swap(sbox[i], sbox[j]);
        }
    }
    return sbox;
}

std::vector<uint8_t> VaultChip::transform(const std::vector<uint8_t>& input,
                                          const std::string& key, int mode) {
    if (key.empty()) throw std::invalid_argument("Key cannot be empty");

    std::vector<uint8_t> sbox = buildSBox(key);

    std::vector<uint8_t> invSbox(256);
    for (int i = 0; i < 256; ++i) invSbox[sbox[i]] = static_cast<uint8_t>(i);

    uint32_t state = 0xC0FFEE11u;
    for (size_t i = 0; i < key.size(); ++i) {
        state = state * 16777619u ^ static_cast<uint8_t>(key[i]);
    }

    std::vector<uint8_t> out(input.size());
    uint8_t chain = 0xA5;

    for (size_t i = 0; i < input.size(); ++i) {
        uint8_t ks = nextKeystream(state);
        uint8_t pos = static_cast<uint8_t>(i & 0xFF);

        if (mode == 0) {
            uint8_t mixed = sbox[(input[i] + pos + chain) & 0xFF];
            uint8_t result = static_cast<uint8_t>((mixed + ks) & 0xFF);
            out[i] = result;
            chain = result;
        } else {
            uint8_t mixed = static_cast<uint8_t>((input[i] - ks) & 0xFF);
            uint8_t result = invSbox[mixed];
            result = static_cast<uint8_t>((result - pos - chain) & 0xFF);
            out[i] = result;
            chain = input[i];
        }
    }
    return out;
}

std::string VaultChip::encodePrintable(const std::vector<uint8_t>& data) {
    std::string encoded;
    unsigned int val = 0;
    int valb = -6;

    for (uint8_t c : data) {
        val = (val << 8) + c;
        valb += 8;
        while (valb >= 0) {
            encoded.push_back(BASE64_CHARS[(val >> valb) & 0x3Fu]);
            valb -= 6;
        }
    }

    if (valb > -6) {
        encoded.push_back(BASE64_CHARS[((val << 8) >> (valb + 8)) & 0x3Fu]);
    }

    while (encoded.size() % 4) {
        encoded.push_back('=');
    }

    return encoded;
}

std::vector<uint8_t> VaultChip::decodePrintable(const std::string& encoded) {
    std::vector<uint8_t> decoded;
    std::vector<int> T(256, -1);

    for (int i = 0; i < 64; i++) {
        T[static_cast<unsigned char>(BASE64_CHARS[i])] = i;
    }

    unsigned int val = 0;
    int valb = -8;

    for (unsigned char c : encoded) {
        if (T[c] == -1) break;
        val = (val << 6) + static_cast<unsigned int>(T[c]);
        valb += 6;
        if (valb >= 0) {
            decoded.push_back(static_cast<uint8_t>((val >> valb) & 0xFFu));
            valb -= 8;
        }
    }

    return decoded;
}

std::string VaultChip::encrypt(const std::string& plaintext, const std::string& key) {
    std::vector<uint8_t> bytes(plaintext.begin(), plaintext.end());
    std::vector<uint8_t> out = transform(bytes, key, 0);
    return encodePrintable(out);
}

std::string VaultChip::decrypt(const std::string& ciphertext, const std::string& key) {
    std::vector<uint8_t> bytes = decodePrintable(ciphertext);
    std::vector<uint8_t> out = transform(bytes, key, 1);
    return std::string(out.begin(), out.end());
}