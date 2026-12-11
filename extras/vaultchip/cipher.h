#ifndef VAULTCHIP_H
#define VAULTCHIP_H

#include <string>
#include <vector>
#include <cstdint>

class VaultChip {
public:
    static std::string encrypt(const std::string& plaintext, const std::string& key);
    static std::string decrypt(const std::string& ciphertext, const std::string& key);
    static std::string encodePrintable(const std::vector<uint8_t>& data);
    static std::vector<uint8_t> decodePrintable(const std::string& encoded);

private:
    static const std::string BASE64_CHARS;
    static std::vector<uint8_t> buildSBox(const std::string& key);
    static uint8_t nextKeystream(uint32_t& state);
    static std::vector<uint8_t> transform(const std::vector<uint8_t>& input,
                                          const std::string& key, int mode);
};

#endif