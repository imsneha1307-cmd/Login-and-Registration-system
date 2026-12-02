#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <random>
#include <cstdint>
#include <limits>
using namespace std;

typedef uint32_t u32;

u32 rotr(u32 x, int n) {
    return (x >> n) | (x << (32 - n));
}

string sha256(const string &text) {
    const u32 k[64] = {
        0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
        0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
        0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
        0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
        0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
        0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
        0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
        0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2
    };

    u32 h[8] = {
        0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,
        0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19
    };

    string data = text;
    uint64_t totalBits = (uint64_t)text.size() * 8;

    data += (char)0x80;
    while (data.size() % 64 != 56) {
        data += (char)0;
    }
    for (int i = 7; i >= 0; i--) {
        data += (char)((totalBits >> (i * 8)) & 0xff);
    }

    for (size_t start = 0; start < data.size(); start += 64) {
        u32 w[64];

        for (int i = 0; i < 16; i++) {
            w[i] = ((u32)(unsigned char)data[start + i * 4] << 24) |
                   ((u32)(unsigned char)data[start + i * 4 + 1] << 16) |
                   ((u32)(unsigned char)data[start + i * 4 + 2] << 8) |
                   ((u32)(unsigned char)data[start + i * 4 + 3]);
        }

        for (int i = 16; i < 64; i++) {
            u32 s0 = rotr(w[i - 15], 7) ^ rotr(w[i - 15], 18) ^ (w[i - 15] >> 3);
            u32 s1 = rotr(w[i - 2], 17) ^ rotr(w[i - 2], 19) ^ (w[i - 2] >> 10);
            w[i] = w[i - 16] + s0 + w[i - 7] + s1;
        }

        u32 a = h[0], b = h[1], c = h[2], d = h[3];
        u32 e = h[4], f = h[5], g = h[6], hh = h[7];

        for (int i = 0; i < 64; i++) {
            u32 S1 = rotr(e, 6) ^ rotr(e, 11) ^ rotr(e, 25);
            u32 ch = (e & f) ^ (~e & g);
            u32 temp1 = hh + S1 + ch + k[i] + w[i];
            u32 S0 = rotr(a, 2) ^ rotr(a, 13) ^ rotr(a, 22);
            u32 maj = (a & b) ^ (a & c) ^ (b & c);
            u32 temp2 = S0 + maj;

            hh = g;
            g = f;
            f = e;
            e = d + temp1;
            d = c;
            c = b;
            b = a;
            a = temp1 + temp2;
        }

        h[0] += a; h[1] += b; h[2] += c; h[3] += d;
        h[4] += e; h[5] += f; h[6] += g; h[7] += hh;
    }

    const char *digits = "0123456789abcdef";
    string result;
    for (int i = 0; i < 8; i++) {
        for (int shift = 28; shift >= 0; shift -= 4) {
            result += digits[(h[i] >> shift) & 0xf];
        }
    }
    return result;
}

string makeSalt() {
    static random_device rd;
    const char *digits = "0123456789abcdef";
    string salt;
    for (int i = 0; i < 16; i++) {
        salt += digits[rd() % 16];
    }
    return salt;
}

const string FILE_NAME = "users.txt";

bool validUsername(const string &name) {
    if (name.size() < 3 || name.size() > 20) {
        return false;
    }
    for (char ch : name) {
        if (!isalnum((unsigned char)ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

bool validPassword(const string &pass) {
    if (pass.size() < 6) {
        return false;
    }
    for (char ch : pass) {
        if (isspace((unsigned char)ch)) {
            return false;
        }
    }
    return true;
}

bool findUser(const string &username, string &salt, string &hash) {
    ifstream file(FILE_NAME);
    string line;

    while (getline(file, line)) {
        istringstream ss(line);
        string savedName, savedSalt, savedHash;
        if (ss >> savedName >> savedSalt >> savedHash) {
            if (savedName == username) {
                salt = savedSalt;
                hash = savedHash;
                return true;
            }
        }
    }
    return false;
}

void registerUser() {
    string username, password, salt, hash;

    cout << "\n--- Register ---\n";
    cout << "Username (3-20 chars, letters/numbers/_): ";
    cin >> username;

    if (!validUsername(username)) {
        cout << "Error: invalid username.\n";
        return;
    }
    if (findUser(username, salt, hash)) {
        cout << "Error: username already exists.\n";
        return;
    }

    cout << "Password (min 6 chars, no spaces): ";
    cin >> password;

    if (!validPassword(password)) {
        cout << "Error: invalid password.\n";
        return;
    }

    salt = makeSalt();
    hash = sha256(salt + password);

    ofstream file(FILE_NAME, ios::app);
    if (!file) {
        cout << "Error: could not write to file.\n";
        return;
    }
    file << username << " " << salt << " " << hash << "\n";
    cout << "Registration successful! You can now log in.\n";
}

void loginUser() {
    string username, password, salt, hash;

    cout << "\n--- Login ---\n";
    cout << "Username: ";
    cin >> username;
    cout << "Password: ";
    cin >> password;

    if (!findUser(username, salt, hash)) {
        cout << "Error: user not found.\n";
        return;
    }

    if (sha256(salt + password) == hash) {
        cout << "Login successful! Welcome, " << username << ".\n";
    } else {
        cout << "Error: incorrect password.\n";
    }
}

int main() {
    while (true) {
        cout << "\n===== Login & Registration System =====\n";
        cout << "1. Register\n2. Login\n3. Exit\nChoice: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter 1, 2 or 3.\n";
            continue;
        }

        if (choice == 1) {
            registerUser();
        } else if (choice == 2) {
            loginUser();
        } else if (choice == 3) {
            cout << "Goodbye!\n";
            break;
        } else {
            cout << "Invalid choice.\n";
        }
    }
    return 0;
}
