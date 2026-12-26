// Лаба 2. Система защиты целостности файлов с помощью HMAC (OpenSSL).
// Использование:
//   mac_tool init <ключ> <файл1> [файл2 ...]  — создать манифест HMAC
//   mac_tool check <ключ> <манифест>          — проверить целостность файлов
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>
#include <string>

#include <openssl/hmac.h>

using namespace std;

string hmacHex(const string& key, const string& data) {
    unsigned char md[EVP_MAX_MD_SIZE];
    unsigned int len = 0;
    HMAC(EVP_sha256(), key.data(), (int)key.size(),
         (const unsigned char*)data.data(), data.size(), md, &len);
    ostringstream hex;
    for (unsigned int i = 0; i < len; ++i) hex << setw(2) << setfill('0') << (int)md[i];
    return hex.str();
}

string readFile(const string& path) {
    ifstream f(path, ios::binary);
    if (!f) { cerr << "Не удалось открыть файл: " << path << "\n"; exit(1); }
    return {istreambuf_iterator<char>(f), istreambuf_iterator<char>()};
}

void writeManifest(const string& path, const map<string, string>& m) {
    ofstream f(path);
    for (const auto& [file, mac] : m) f << mac << "  " << file << "\n";
}

map<string, string> readManifest(const string& path) {
    map<string, string> m;
    ifstream f(path);
    string mac, file;
    while (f >> mac >> file) m[file] = mac;
    return m;
}

int main(int argc, char** argv) {
    if (argc < 4) {
        cerr << "Использование:\n  " << argv[0] << " init <ключ> <файл...>\n  "
             << argv[0] << " check <ключ> <манифест>\n";
        return 1;
    }
    string cmd = argv[1], key = argv[2];
    if (cmd == "init") {
        map<string, string> manifest;
        for (int i = 3; i < argc; ++i) manifest[argv[i]] = hmacHex(key, readFile(argv[i]));
        writeManifest("manifest.txt", manifest);
        cout << "Манифест сохранён (manifest.txt), файлов: " << manifest.size() << "\n";
    } else if (cmd == "check") {
        auto manifest = readManifest(argv[3]);
        int bad = 0;
        for (const auto& [file, mac] : manifest) {
            string actual = hmacHex(key, readFile(file));
            bool ok = (actual == mac);
            bad += !ok;
            cout << file << ": " << (ok ? "OK" : "ИЗМЕНЁН!") << "\n";
        }
        return bad ? 2 : 0;
    }
    return 0;
}
