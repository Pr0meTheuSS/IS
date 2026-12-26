// Лаба 3. Распределение ключей посредством Диффи–Хеллмана.
// Пользователи задаются параметром; таблица ключей; выбор пары абонентов;
// вывод промежуточных действий и общего секретного ключа; цикл до «Выход».
#include <iostream>
#include <openssl/bn.h>
#include <vector>

using namespace std;

struct Bn {
    BIGNUM* n = BN_new();
    Bn() {}
    ~Bn() { BN_free(n); }
};

static string bn2s(const BIGNUM* b) {
    char* s = BN_bn2dec(b);
    string r = s;
    OPENSSL_free(s);
    return r;
}

// Быстрое возведение по модулю (BIGNUM): base^exp mod p
Bn* modexp(const BIGNUM* base, const BIGNUM* exp, const BIGNUM* p, BN_CTX* ctx) {
    Bn* r = new Bn;
    BN_mod_exp(r->n, base, exp, p, ctx);
    return r;
}

int main() {
    int nUsers;
    cout << "Число пользователей: ";
    cin >> nUsers;

    // Общие параметры DH: стандартное 2048-битное простое p (RFC 3526) и генератор g = 2
    Bn p, g;
    BN_set_word(g.n, 2);
    p.n = BN_get_rfc3526_prime_2048(NULL);

    BN_CTX* ctx = BN_CTX_new();
    vector<Bn*> priv, pub;
    cout << "Сгенерированы закрытые ключи x_i и открытые y_i = g^x_i mod p:\n";
    for (int i = 0; i < nUsers; ++i) {
        Bn* x = new Bn; Bn* y = new Bn;
        BN_rand_range(x->n, p.n);          // закрытый ключ: случайный
        BN_mod_exp(y->n, g.n, x->n, p.n, ctx); // открытый ключ
        priv.push_back(x); pub.push_back(y);
        cout << "  Пользователь " << i + 1 << ":  x=" << bn2s(x->n)
             << "  y=" << bn2s(y->n) << "\n";
    }

    // Интерактив: выбор пары абонентов
    while (true) {
        int a, b;
        cout << "\nВыберите двух абонентов (1..n, 0 = выход): ";
        if (!(cin >> a >> b) || a == 0 || b == 0) break;
        if (a < 1 || b < 1 || a > nUsers || b > nUsers) { cout << "Неверный ввод\n"; continue; }

        // Общий ключ: K = (y_b)^x_a mod p = (y_a)^x_b mod p
        Bn* K = modexp(pub[b - 1]->n, priv[a - 1]->n, p.n, ctx);
        Bn* K2 = modexp(pub[a - 1]->n, priv[b - 1]->n, p.n, ctx);
        cout << "Шаг 1: K_ab = (y_" << b << ")^x_" << a << " mod p = " << bn2s(K->n) << "\n";
        cout << "Шаг 2: K_ba = (y_" << a << ")^x_" << b << " mod p = " << bn2s(K2->n) << "\n";
        cout << "Совпадают: " << (BN_cmp(K->n, K2->n) == 0 ? "да" : "нет") << "\n";
        cout << "ОБЩИЙ СЕКРЕТНЫЙ КЛЮЧ: " << bn2s(K->n) << "\n";
        delete K; delete K2;
    }
    BN_CTX_free(ctx);
    return 0;
}
