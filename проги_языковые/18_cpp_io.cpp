#include <iostream>
#include <fstream>
#include <string>

void keyboard() {
    int x;
    std::cin >> x;
    std::cout << x << '\n';
}

void line_input() {
    std::string s;
    std::getline(std::cin, s);
}

void files() {
    std::ifstream in("in.txt");
    std::ofstream out("out.txt");
    int x;
    while (in >> x) out << x << '\n';
    in.close();
    out.close();
}

// std::fstream f("a.bin", std::ios::in | std::ios::out | std::ios::binary);
// f.read(char_pointer, n); f.write(char_pointer, n);
// f.seekg(pos); f.seekp(pos); f.tellg(); f.tellp();
// Режимы: in, out, app, trunc, binary, ate.
// Проверки потока: good(), fail(), eof(), bad(); clear() — сброс флагов.
