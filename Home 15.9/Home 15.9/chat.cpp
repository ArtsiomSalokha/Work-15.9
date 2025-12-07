#include "chat.h"

Chat::Chat() {
    data_count = 0;
    for (int i = 0; i < SIZE; i++) data[i].status = free;
}

int Chat::hash_func(char login[LOGINLENGTH], int i) {
    const double A = 0.6180339887; // метод умножения
    unsigned int sum = 0;
    for (int j = 0; j < strlen(login); j++) sum += login[j];
    double frac = (sum * A) - (int)(sum * A);
    int baseIndex = (int)(SIZE * frac);
    return (baseIndex + i * i) % SIZE; // квадратичное пробирование
}

void Chat::reg(char _login[LOGINLENGTH], char _pass[], int pass_length) {
    uint* digest = sha1(_pass, pass_length);
    for (int i = 0; i < SIZE; i++) {
        int index = hash_func(_login, i);
        if (data[index].status == free || data[index].status == deleted) {
            data[index] = AuthData(_login, digest);
            data_count++;
            return;
        }
    }
    delete[] digest; // если таблица переполнена
}

bool Chat::login(char _login[LOGINLENGTH], char _pass[], int pass_length) {
    for (int i = 0; i < SIZE; i++) {
        int index = hash_func(_login, i);
        if (data[index].status == free) return false;
        if (data[index].status == engaged && strcmp(data[index].login, _login) == 0) {
            uint* digest = sha1(_pass, pass_length);
            bool cmp = !memcmp(data[index].pass_sha1_hash, digest, SHA1HASHLENGTHBYTES);
            delete[] digest;
            return cmp;
        }
    }
    return false;
}
