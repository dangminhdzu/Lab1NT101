#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

// Sinh khoa ngau nhien co cung do dai voi thong diep
string generateKey(int length) {
    string key = "";
    for (int i = 0; i < length; i++) {
        char randomChar = 'A' + rand() % 26; // sinh ki tu A-Z
        key += randomChar;
    }
    return key;
}

// Ma hoa OTP 
string otpEncrypt(const string &plain, const string &key) {
    string cipher = "";
    for (size_t i = 0; i < plain.size(); i++) {
        char p = toupper(plain[i]);
        if (p >= 'A' && p <= 'Z') {
            int pi = p - 'A';
            int ki = toupper(key[i]) - 'A';
            int ci = (pi + ki) % 26;
            cipher += char('A' + ci);
        } else {
            cipher += plain[i];
        }
    }
    return cipher;
}

// Giai ma OTP
string otpDecrypt(const string &cipher, const string &key) {
    string plain = "";
    for (size_t i = 0; i < cipher.size(); i++) {
        char c = toupper(cipher[i]);
        if (c >= 'A' && c <= 'Z') {
            int ci = c - 'A';
            int ki = toupper(key[i]) - 'A';
            int pi = (ci - ki + 26) % 26;
            plain += char('A' + pi);
        } else {
            plain += cipher[i];
        }
    }
    return plain;
}

int main() {
    srand(time(0));

    string message =
        "Cryptography is the science of securing communication. "
        "It uses mathematics and algorithms to protect messages. "
        "The one time pad is unique because it can achieve perfect secrecy.";

    cout << "Thong diep (~50 chu): " << endl << message << endl << endl;

    string key = generateKey(message.size());
    cout << "Khoa ngau nhien: " << key << endl << endl;

    string cipher = otpEncrypt(message, key);
    cout << "Cipher text: " << cipher << endl << endl;

    string decrypted = otpDecrypt(cipher, key);
    cout << "Decrypted text: " << decrypted << endl;

    return 0;
}
