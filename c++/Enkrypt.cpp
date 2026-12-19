/* KOMPILACJA - g++ Enkrypt.cpp -o Enkrypt -lssl -lcrypto
    .\Enkrypt */

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <openssl/sha.h>
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <stdexcept>

using namespace std;

class Plik {
public:
    vector<char> wczytaj(string sciezka) {
        ifstream plik(sciezka, ios::binary);
        vector<char>  dane;

        char bajt;
        while (plik.get(bajt)) {
            dane.push_back(bajt);
        }

        return dane;
    }

    void zapisz(string sciezka, vector <char> dane) {
        ofstream plik(sciezka, ios::binary);

        for (char bajt : dane) {
            plik.put(bajt);
        }
    }
    int rozmiar(string sciezka) {
        vector<char> dane = wczytaj(sciezka);
        return dane.size();
    }
};

class Haszer {
public:
    vector<char> sha256(string tekst) {
        unsigned char wynik[32];
        SHA256((unsigned char*)tekst.c_str(), tekst.size(), wynik);

        vector<char> klucz;
        for (int i = 0; i < 32; i ++){
            klucz.push_back(wynik[i]);
        }
        return klucz;
    }
    
    string naHex(vector<char> dane) {
        const char* znaki = "0123456789abcdef";
        string tekst = "";
        for (char b : dane) {
            unsigned char u = b;
            tekst += znaki[u / 16];
            tekst += znaki[u % 16];
        }
        return tekst;
    }
};

class Szyfr {
public:
    virtual vector<char> szyfruj(vector<char> dane) = 0;
    virtual vector<char> deszyfruj(vector<char> dane)= 0;
    virtual string nazwa() = 0;
    virtual ~Szyfr() {}
};

class AesSzyfr : public Szyfr {
private:
    vector<char> klucz;

public:
    AesSzyfr(vector<char> k) {
        klucz = k;
    }
    
    vector<char> szyfruj(vector<char> dane) override {
        unsigned char iv[16];
        RAND_bytes(iv, 16);

        vector<unsigned char> wyjscie(dane.size() + 16);
        int dl1 = 0, dl2 = 0;

        EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
        EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), nullptr,
                     (unsigned char*)klucz.data(), iv);
        EVP_EncryptUpdate(ctx, wyjscie.data(), &dl1,
                     (unsigned char*)dane.data(), dane.size());
        EVP_EncryptFinal_ex(ctx, wyjscie.data() + dl1, &dl2);
        EVP_CIPHER_CTX_free(ctx);
        
        vector<char> wynik;
        for (int i = 0; i < 16; i ++) {
            wynik.push_back(iv[i]);
        }
        for (int i = 0; i < dl1 + dl2; i++){
            wynik.push_back(wyjscie[i]);
        }
        return wynik;
    }

    vector<char> deszyfruj(vector<char> dane) override {
        if (dane.size() < 32) {
            throw runtime_error("Plik jest za krótki");
        }
        
        unsigned char iv[16];
        for (int i = 0; i < 16; i++)  {
            iv[i] = dane[i];
        }

        int dlugosc = dane.size() - 16;
        vector<unsigned char> wyjscie(dlugosc);
        int dl1 = 0, dl2 = 0;

        EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
        EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), nullptr,
                        (unsigned char*)klucz.data(), iv);
        EVP_DecryptUpdate(ctx, wyjscie.data(), &dl1,
                        (unsigned char*)dane.data() + 16, dlugosc);
        
        if (EVP_DecryptFinal_ex(ctx, wyjscie.data() + dl1, &dl2) !=1){
            EVP_CIPHER_CTX_free(ctx);
            throw runtime_error("Zle haslo lub uszkodzony plik");
        }
        EVP_CIPHER_CTX_free(ctx);

        vector<char> wynik;
        for(int i = 0; i < dl1 + dl2; i++) {
            wynik.push_back(wyjscie[i]);
        }
        return wynik;
    }
    string nazwa() override {
        return "AES-256-CBC";
    }
};

class ChaChaSzyfr : public Szyfr {
private:
    vector<char> klucz;

public:
    ChaChaSzyfr(vector<char> k) {
        klucz = k;
    }
    
    vector<char> szyfruj(vector<char> dane) override {
        unsigned char iv[16];
        RAND_bytes(iv, 16);

        vector<unsigned char> wyjscie(dane.size() + 16);
        int dl1 = 0, dl2 = 0;

        EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
        EVP_EncryptInit_ex(ctx, EVP_chacha20(), nullptr,
                     (unsigned char*)klucz.data(), iv);
        EVP_EncryptUpdate(ctx, wyjscie.data(), &dl1,
                     (unsigned char*)dane.data(), dane.size());
        EVP_EncryptFinal_ex(ctx, wyjscie.data() + dl1, &dl2);
        EVP_CIPHER_CTX_free(ctx);
        
        vector<char> wynik;
        for (int i = 0; i < 16; i ++) {
            wynik.push_back(iv[i]);
        }
        for (int i = 0; i < dl1 + dl2; i++){
            wynik.push_back(wyjscie[i]);
        }
        return wynik;
    }

    vector<char> deszyfruj(vector<char> dane) override {
        if (dane.size() < 16) {
            throw runtime_error("Plik jest za krótki");
        }
        
        unsigned char iv[16];
        for (int i = 0; i < 16; i++)  {
            iv[i] = dane[i];
        }

        int dlugosc = dane.size() - 16;
        vector<unsigned char> wyjscie(dlugosc);
        int dl1 = 0, dl2 = 0;

        EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
        EVP_DecryptInit_ex(ctx, EVP_chacha20(), nullptr,
                        (unsigned char*)klucz.data(), iv);
        EVP_DecryptUpdate(ctx, wyjscie.data(), &dl1,
                        (unsigned char*)dane.data() + 16, dlugosc);
        EVP_DecryptFinal_ex(ctx, wyjscie.data() + dl1, &dl2);
        EVP_CIPHER_CTX_free(ctx);

        vector<char> wynik;
        for(int i = 0; i < dl1 + dl2; i++) {
            wynik.push_back(wyjscie[i]);
        }
        return wynik;
    }
    string nazwa() override {
        return "ChaCha20";
    }
};

class JakisSzyfr : public Szyfr {
public:
    vector<char> szyfruj(vector<char> dane) override {
        for (int i = 0; i < dane.size(); i++) {
            dane[i] = dane[i] + 1;
        }
        return dane;
    }
    vector<char> deszyfruj(vector<char> dane) override {
        for (int i = 0; i < dane.size(); i++) {
            dane[i] = dane[i] - 1;
        }
    
        return dane;
    }

    string nazwa() override {
        return "JakisSzyfr";
    }
};

class DrugiJakisSzyfr : public Szyfr {
public:
    vector<char> szyfruj(vector<char> dane) override{
        for (int i = 0; i < dane.size(); i++) {
            dane[i] = dane[i] - 1;
        }
        return dane;
    }
    vector<char> deszyfruj(vector<char> dane) override{
        for (int i = 0; i < dane.size(); i++) {
            dane[i] = dane[i] + 1;
        }
        return dane;
    }
    
    string nazwa() override {
        return "DrugiJakiSszyfr";
    }
};

int main() {
    Haszer h;
    Plik pl;
    string haslo;

    vector<char> klucz = h.sha256(haslo);
    Szyfr* szyfr = nullptr;
    int wybor;
    cout << "Wybierz szyf (1 - AES, 2 - ChaCha20): ";
    cin >> wybor;

    if (wybor == 1) {
        szyfr = new AesSzyfr(klucz);
    } else if (wybor == 2) {
        szyfr = new ChaChaSzyfr(klucz);
    }
    else {
        cout << "Wybierz miedzy 1 a 2";
        return 0;
    }

    cout << "Podaj haslo: ";
    cin >> haslo;

    try {
        vector<char> dane = pl.wczytaj("dx.txt");
        pl.zapisz("zaszyfrowane.txt", szyfr->szyfruj(dane));

        vector<char> zaszyfrowane = pl.wczytaj("zaszyfrowane.txt");
        pl.zapisz("odszyfrowane.txt", szyfr->deszyfruj(zaszyfrowane));

        cout << "Uzyto szyfru: " << szyfr->nazwa() << "\n";
    } catch (const exception& e) {
        cout << "Blad: " << e.what() << "\n";
    }

    cout << "Rozmiar pliku: " << pl.rozmiar("zaszyfrowane.txt") << " bajtow/y\n";

    delete szyfr;
    return 0;    
}
