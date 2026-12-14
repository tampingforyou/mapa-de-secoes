#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

int main(int argc, char** argv) try {
    if (argc != 2) throw std::runtime_error("uso: mapa-de-secoes arquivo.exe");
    std::ifstream file(argv[1], std::ios::binary | std::ios::ate);
    if (!file) throw std::runtime_error("nao consegui abrir o arquivo");
    const auto length = static_cast<std::streamoff>(file.tellg());
    auto read = [&](std::int64_t offset, int count) {
        std::array<unsigned char, 8> bytes{};
        if (offset < 0 || offset > length - count ||
            !file.seekg(offset).read(reinterpret_cast<char*>(bytes.data()), count))
            throw std::runtime_error("cabecalho incompleto");
        return bytes;
    };
    auto number = [&](std::int64_t offset, int count = 4) {
        auto bytes = read(offset, count);
        std::int64_t result = 0;
        while (count) result = result * 256 + bytes[--count];
        return result;
    };
    if (number(0, 2) != 0x5a4d) throw std::runtime_error("assinatura MZ ausente");
    const auto pe = number(60);
    if (pe < 64 || number(pe) != 0x4550) throw std::runtime_error("assinatura PE ausente");
    const auto count = number(pe + 6, 2);
    const auto size = number(pe + 20, 2);
    const auto magic = number(pe + 24, 2);
    if (!count || count > 96 || (magic != 0x10b && magic != 0x20b) ||
        size < (magic == 0x20b ? 112 : 96))
        throw std::runtime_error("cabecalho invalido");
    const auto table = pe + 24 + size;
    if (table + count * 40 > length) throw std::runtime_error("tabela de secoes incompleta");
    std::cout << (magic == 0x20b ? "PE32+" : "PE32") << " / " << count
              << " secoes\nSECAO        ARQ HEX    RVA HEX    BYTES       ACESSO\n";
    for (int i = 0; i < count; ++i) {
        const auto row = table + 40 * i;
        std::string name;
        for (auto c : read(row, 8)) {
            if (!c) break;
            name += c >= 32 && c <= 126 ? static_cast<char>(c) : '?';
        }
        const auto bytes = number(row + 16), offset = number(row + 20);
        if (bytes && offset + bytes > length) throw std::runtime_error("secao fora do arquivo");
        const auto flags = number(row + 36);
        std::cout << std::left << std::setw(13) << name << std::hex
                  << std::setw(11) << offset << std::setw(11) << number(row + 12)
                  << std::dec << std::setw(12) << bytes
                  << (flags & 0x40000000 ? 'R' : '-')
                  << (flags & 0x80000000 ? 'W' : '-')
                  << (flags & 0x20000000 ? 'X' : '-') << '\n';
    }
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
