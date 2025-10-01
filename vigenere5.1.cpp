#include <iostream>
#include <string>
#include <cctype>
using namespace std;

// ham chuyen chu cai A-Z thanh 0-25
int charToInt(char c) {
    if (isupper(c)) return c - 'A';
    if (islower(c)) return c - 'a';
    return -1; // khong phai chu
}

// ham chuyen to 0-25 ve chu cai
char intToChar(int x, bool isUpper) {
    if (isUpper) return char('A' + x);
    return char('a' + x);
}

// ham ma hoa Vigenere
string vigenereEncrypt(const string &text, const string &key) {
    string result = "";
    int m = key.size();
    int keyIndex = 0;

    for (char c : text) {
        int pi = charToInt(c);
        if (pi != -1) { //xac dinh ki tu co phai chu cai hay khong
            int ki = charToInt(key[keyIndex % m]);
            int ci = (pi + ki) % 26;
            result += intToChar(ci, isupper(c));
            keyIndex++;
        } else {
            result += c; // giu nguyen ki tu khong phai chu
        }
    }
    return result;
}

// Ham giai ma Vigenere
string vigenereDecrypt(const string &cipher, const string &key) {
    string result = "";
    int m = key.size();
    int keyIndex = 0;

    for (char c : cipher) {
        int ci = charToInt(c);
        if (ci != -1) {
            int ki = charToInt(key[keyIndex % m]);
            int pi = (ci - ki + 26) % 26;
            result += intToChar(pi, isupper(c));
            keyIndex++;
        } else {
            result += c;
        }
    }
    return result;
}

int main() {
    string message =
        "On the one hand, there are compelling reasons why growing use of social media leads to social isolation. To begin with, Users may suffer from unnecessary pressures due to excessive exposure to social media. Many posts or videos are unrealistic that they constantly share on social media such as Facebook or Thread, leading to loss of confidence when people approach these contents. For instance, Thread has become prevalent among young people that many of them often show off their achievements that are highly competitive and unreliable, making people get a sense of insecurity. Therefore, people are easily isolated in society.";
    
    string key = "antoanmangmaytinh";

    cout << "Original Message:\n" << message << "\n\n";

    string encrypted = vigenereEncrypt(message, key);
    cout << "Encrypted Message:\n" << encrypted << "\n\n";

    string decrypted = vigenereDecrypt(encrypted, key);
    cout << "Decrypted Message:\n" << decrypted << "\n";

    return 0;
}
