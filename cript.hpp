#include <vector>
#include <iostream>
#include <numeric>
#include <iomanip>
#include <iterator>
#include <chrono>
#include <random>
#include <omp.h>


#ifndef H_CRIPT
#define H_CRIPT

const unsigned char substitution_look_up[] = {
    127, 183, 119,  53, 202, 218, 142, 247,  13,  87,  28,  77, 171,  34, 134, 207,  14, 184,
    225,  94,  84, 125, 253, 147,  82, 187,  35, 249, 145, 250, 130, 236, 104, 245, 235,  57,
    123, 148,  78,  60,  45, 179, 208, 226,  43, 126, 210, 172, 209, 201,  44,  19,  31,  17,
     47, 151, 198,  30, 203, 251, 160,  37,  90,  65,  68, 246,  27, 248,  12, 173, 205, 162,
    174, 194,  20, 188, 215,  49,  72,   7, 156,  58,  91, 206, 108, 149,  83,  56, 185, 158,
     24, 114, 159, 118, 197, 230,  73, 229,  81,  55,  69,   4,  54, 163, 216,  26, 211,  15,
    105, 232,  41,   1,  10, 140, 146,  32,  36,  18,  99,   6,  97, 176, 239,  74, 138,  16,
     42, 169,  33, 101,  40, 181, 124, 217,  39,   8, 135, 112, 144, 141,  96, 117, 224,  21,
     23, 219, 227, 113, 196, 212, 195, 221, 128, 204, 170, 182, 121, 189,   2, 193, 177, 167,
    103, 139, 223,  98,  61, 111,  88, 155, 228, 240,  71, 238,  63, 220,   5,  48,  66, 143,
    191,  79, 222, 152, 190, 241, 154, 137, 161,  25,  46,  11, 237, 192,  50,  64, 254, 153,
    100,  22, 157, 110,  29,  89,  52, 200, 165, 150, 233, 120, 136,   3,  51,  93, 213,   9,
    234,   0, 231, 115, 180, 131, 243,  76,  85, 242,  86, 122, 244, 168, 186,  80, 164, 175,
     92, 214, 199, 178, 116, 166,  67,  75,  38, 255,  70,  59, 133, 132, 107,  62, 109,  95,
    129, 106, 102, 252,
};

const unsigned char inv_substitution_look_up[] = {
    217, 111, 158, 211, 101, 176, 119,  79, 135, 215, 112, 191,  68,   8,  16, 107,
    125,  53, 117,  51,  74, 143, 199, 144,  90, 189, 105,  66,  10, 202,  57,  52,
    115, 128,  13,  26, 116,  61, 242, 134, 130, 110, 126,  44,  50,  40, 190,  54,
    177,  77, 194, 212, 204,   3, 102,  99,  87,  35,  81, 245,  39, 166, 249, 174,
    195,  63, 178, 240,  64, 100, 244, 172,  78,  96, 123, 241, 223,  11,  38, 181,
    231,  98,  24,  86,  20, 224, 226,   9, 168, 203,  62,  82, 234, 213,  19, 251,
    140, 120, 165, 118, 198, 129, 254, 162,  32, 108, 253, 248,  84, 250, 201, 167,
    137, 147,  91, 219, 238, 141,  93,   2, 209, 156, 227,  36, 132,  21,  45,   0,
    152, 252,  30, 221, 247, 246,  14, 136, 210, 187, 124, 163, 113, 139,   6, 179,
    138,  28, 114,  23,  37,  85, 207,  55, 183, 197, 186, 169,  80, 200,  89,  92,
     60, 188,  71, 103, 232, 206, 239, 161, 229, 127, 154,  12,  47,  69,  72, 233,
    121, 160, 237,  41, 220, 131, 155,   1,  17,  88, 230,  25,  75, 157, 184, 180,
    193, 159,  73, 150, 148,  94,  56, 236, 205,  49,   4,  58, 153,  70,  83,  15,
     42,  48,  46, 106, 149, 214, 235,  76, 104, 133,   5, 145, 175, 151, 182, 164,
    142,  18,  43, 146, 170,  97,  95, 218, 109, 208, 216,  34,  31, 192, 173, 122,
    171, 185, 225, 222, 228,  33,  65,   7,  67,  27,  29,  59, 255,  22, 196, 243
};

#define BLOCK_SIZE 16
#define DEFAULT_N_ROUNDS -1

void apply_substitution(unsigned char* block, unsigned char* key) {
    for (int i=0; i<BLOCK_SIZE; i++) {
        block[i] = substitution_look_up[block[i]];
    }
}

void apply_inv_substitution(unsigned char* block, unsigned char* key) {
    for (int i=0; i<BLOCK_SIZE; i++) {
        block[i] = inv_substitution_look_up[block[i]];
    }
}


const long long fat[] = {
    (long long)1,
    (long long)1,
    (long long)2,
    (long long)6,
    (long long)24,
    (long long)120,
    (long long)720,
    (long long)5040,
    (long long)40320,
    (long long)362880,
    (long long)3628800,
    (long long)39916800,
    (long long)479001600,
    (long long)6227020800,
    (long long)87178291200,
    (long long)1307674368000,
    (long long)20922789888000
};
std::vector<int> get_permutation(unsigned char* round_key) {
    long long x = 0, md = fat[BLOCK_SIZE];
    for (int i=0; i<BLOCK_SIZE; i++) {
        x <<= 1; if (x >= md) x -= md;
        x <<= 1; if (x >= md) x -= md;
        x <<= 1; if (x >= md) x -= md;
        x += round_key[i]; if (x >= md) x -= md;
    }

    std::vector<int> perm;
    std::vector<int> cand(16);
    std::iota(cand.begin(), cand.end(), 0);

    for (int rem=15; rem>=0; rem--) {
        int i = 0;
        for (; x >= fat[rem]; x -= fat[rem]) i++;
        perm.push_back(cand[i]);
        cand.erase(cand.begin() + i);
    }

    return perm;
}

void apply_permutation(unsigned char* block, const std::vector<int>& perm) {
    unsigned char* cpy = (unsigned char*)calloc(BLOCK_SIZE, sizeof(unsigned char));
    for (int i=0; i<BLOCK_SIZE; i++) cpy[i] = block[i];
    for (int i=0; i<BLOCK_SIZE; i++) block[i] = cpy[perm[i]];
    free(cpy);
}

void apply_inv_permutation(unsigned char* block, const std::vector<int>& perm) {
    unsigned char* cpy = (unsigned char*)calloc(BLOCK_SIZE, sizeof(unsigned char));
    for (int i=0; i<BLOCK_SIZE; i++) cpy[i] = block[i];
    for (int i=0; i<BLOCK_SIZE; i++) block[perm[i]] = cpy[i];
    free(cpy);
}

void apply_round_key(unsigned char* block, unsigned char* round_key) {
    for (int i=0; i<BLOCK_SIZE; i++) block[i] = block[i] ^ round_key[i];
}

void expand_key(unsigned char* keys, int i) {
    for (int j = 0; j < BLOCK_SIZE; j++) {
        unsigned char temp;
        if (j == 0) temp = keys[BLOCK_SIZE*i - 1]; 
        else temp = keys[BLOCK_SIZE*i + j - 1];
        temp = substitution_look_up[temp] ^ substitution_look_up[j];
        keys[BLOCK_SIZE*i + j] = keys[BLOCK_SIZE*(i-1) + j] ^ temp;
    }
}

void expand_key(
    unsigned char* keys,
    std::vector<std::vector<int>>& perms,
    unsigned char* key,
    int key_n,
    int n_rounds
) {
    memcpy_s(keys, BLOCK_SIZE*key_n*sizeof(unsigned char), key, BLOCK_SIZE*key_n*sizeof(unsigned char));
    for (int i=key_n; i<n_rounds; i++) expand_key(keys, i);

    perms.clear();
    for (int i=0; i<n_rounds; i++) {
        perms.push_back(get_permutation(keys + 16 * i));
    }
}

void encrypt_block(
    unsigned char* block,
    unsigned char* out,
    unsigned char* keys,
    const std::vector<std::vector<int>>& perms,
    int n_rounds = 10
) {
    memcpy_s(out, BLOCK_SIZE*sizeof(unsigned char), block, BLOCK_SIZE*sizeof(unsigned char));

    for (int i=0; i<n_rounds-1; i++) {
        apply_substitution(out, keys + BLOCK_SIZE*i);
        apply_permutation(out, perms[i]);
        apply_round_key(out, keys + BLOCK_SIZE*i);
    }
    apply_substitution(out, keys + BLOCK_SIZE*(n_rounds-1));
    apply_permutation(out, perms[n_rounds-1]);
}

void decrypt_block(
    unsigned char* block,
    unsigned char* out,
    unsigned char* keys,
    const std::vector<std::vector<int>>& perms,
    int n_rounds
) {
    memcpy_s(out, BLOCK_SIZE*sizeof(unsigned char), block, BLOCK_SIZE*sizeof(unsigned char));

    apply_inv_permutation(out, perms[n_rounds-1]);
    apply_inv_substitution(out, keys + BLOCK_SIZE*(n_rounds-1));
    for (int i=n_rounds-2; i>=0; i--) {
        apply_round_key(out, keys + BLOCK_SIZE*i);
        apply_inv_permutation(out, perms[i]);
        apply_inv_substitution(out, keys + BLOCK_SIZE*i);
    }
}


inline int get_n_rounds(int key_n) { return 8 + key_n; }
inline size_t get_n_blocks(size_t data_size) { return (data_size + BLOCK_SIZE - 1) / BLOCK_SIZE; }

void encrypt(unsigned char* in, size_t in_size, unsigned char* out, unsigned char* key, int key_n, int n_rounds = DEFAULT_N_ROUNDS) {
    if (n_rounds == DEFAULT_N_ROUNDS) n_rounds = get_n_rounds(key_n);

    std::vector<std::vector<int>> perms;
    unsigned char* keys = (unsigned char*)calloc(n_rounds, BLOCK_SIZE*sizeof(unsigned char));
    expand_key(keys, perms, key, key_n, n_rounds);

    for (size_t i=0; i<in_size; i+=BLOCK_SIZE) {
        encrypt_block(in + i, out + i, keys, perms, n_rounds);
    }

    free(keys);
}

void decrypt(unsigned char* in, size_t in_size, unsigned char* out, unsigned char* key, int key_n, int n_rounds = DEFAULT_N_ROUNDS) {
    if (n_rounds == DEFAULT_N_ROUNDS) n_rounds = get_n_rounds(key_n);

    std::vector<std::vector<int>> perms;
    unsigned char* keys = (unsigned char*)calloc(n_rounds, BLOCK_SIZE*sizeof(unsigned char));
    expand_key(keys, perms, key, key_n, n_rounds);

    for (size_t i=0; i<in_size; i+=BLOCK_SIZE) {
        decrypt_block(in + i, out + i, keys, perms, n_rounds);
    }

    free(keys);
}

void encrypt_parallel(unsigned char* in, size_t in_size, unsigned char* out, unsigned char* key, int key_n, int n_rounds = DEFAULT_N_ROUNDS) {
    if (n_rounds == DEFAULT_N_ROUNDS) n_rounds = get_n_rounds(key_n);

    std::vector<std::vector<int>> perms(n_rounds);
    unsigned char* keys = (unsigned char*)calloc(n_rounds, BLOCK_SIZE*sizeof(unsigned char));
    expand_key(keys, perms, key, key_n, n_rounds);

    #pragma omp parallel for
    for (size_t i=0; i<in_size; i+=BLOCK_SIZE) {
        encrypt_block(in + i, out + i, keys, perms, n_rounds);
    }

    free(keys);
}

void decrypt_parallel(unsigned char* in, size_t in_size, unsigned char* out, unsigned char* key, int key_n, int n_rounds = DEFAULT_N_ROUNDS) {
    if (n_rounds == DEFAULT_N_ROUNDS) n_rounds = get_n_rounds(key_n);

    std::vector<std::vector<int>> perms;
    unsigned char* keys = (unsigned char*)calloc(n_rounds, BLOCK_SIZE*sizeof(unsigned char));
    expand_key(keys, perms, key, key_n, n_rounds);

    #pragma omp parallel for
    for (size_t i=0; i<in_size; i+=BLOCK_SIZE) {
        decrypt_block(in + i, out + i, keys, perms, n_rounds);
    }

    free(keys);
}


void cript_demo(unsigned char *data, size_t data_size , unsigned char* key, int key_n, int n_rounds = DEFAULT_N_ROUNDS) {
    size_t n_blocks = get_n_blocks(data_size);
    if (n_rounds == DEFAULT_N_ROUNDS) n_rounds = get_n_rounds(key_n);

    unsigned char* in_buff = (unsigned char*)calloc(BLOCK_SIZE * n_blocks, sizeof(unsigned char));
    memcpy(in_buff, data, data_size);
    for (int i=data_size; i % BLOCK_SIZE; i++) in_buff[i] = BLOCK_SIZE - (data_size%BLOCK_SIZE);

    unsigned char* keys = (unsigned char*)calloc(BLOCK_SIZE * n_rounds, sizeof(unsigned char));
    std::vector<std::vector<int>> perms;
    unsigned char* encrypted = (unsigned char*)calloc(BLOCK_SIZE * n_blocks, sizeof(unsigned char));
    unsigned char* decrypted = (unsigned char*)calloc(BLOCK_SIZE * n_blocks, sizeof(unsigned char));

    expand_key(keys, perms, key, key_n, n_rounds);
    encrypt(in_buff, n_blocks * BLOCK_SIZE, encrypted, key, key_n);
    decrypt(encrypted, n_blocks * BLOCK_SIZE, decrypted, key, key_n);

    std::cout << "[ CRIPTOSISTEMA ORIGINAL DEMO ]\n";

    std::cout << std::setw(10) << "(A/B) " << "chave:\n";
    std::cout << std::setw(10) << "> ";
    for (int i=0; i<BLOCK_SIZE*key_n; i++) std::cout << std::hex << std::setw(2) << (int)key[i] << ' ';
    std::cout << '\n';

    std::cout << std::setw(10) << " " << "chaves de rodada:\n";
    for (int i=0; i<n_rounds; i++) {
        std::cout << std::setw(10) << "> ";
        for (int j=0; j<BLOCK_SIZE; j++) std::cout << std::hex << std::setw(2) << (int)keys[BLOCK_SIZE*i+j] << ' ';
        std::cout << '\n';
    }

    std::cout << std::setw(10) << " " << "permutações de rodada:\n";
    for (int i=0; i<n_rounds; i++) {
        std::cout << std::setw(10) << "> ";
        for (int j=0; j<BLOCK_SIZE; j++) std::cout << std::dec << std::setw(2) << perms[i][j] << ' ';
        std::cout << '\n';
    }

    std::cout << std::setw(10) << "(Alice) " << "mensagem:\n";
    for (int i=0; i<n_blocks; i++) {
        std::cout << std::setw(10) << "> ";
        for (int j=0; j<BLOCK_SIZE; j++) std::cout << std::hex << std::setw(2) << (int)in_buff[i*BLOCK_SIZE+j] << ' ';
        std::cout << '\n';
    }

    std::cout << std::setw(10) << "(public) " << "encrypted:\n";
    for (int i=0; i<n_blocks; i++) {
        std::cout << std::setw(10) << "> ";
        for (int j=0; j<BLOCK_SIZE; j++) std::cout << std::hex << std::setw(2) << (int)encrypted[i*BLOCK_SIZE+j] << ' ';
        std::cout << '\n';
    }

    std::cout << std::setw(10) << "(Bob) " << "decripted:\n";
    for (int i=0; i<n_blocks; i++) {
        std::cout << std::setw(10) << "> ";
        for (int j=0; j<BLOCK_SIZE; j++) std::cout << std::hex << std::setw(2) << (int)decrypted[i*BLOCK_SIZE+j] << ' ';
        std::cout << '\n';
    }

    free(encrypted);
    free(decrypted);
}


void cript_benchmark(std::vector<int> &key_sizes, std::vector<int> &message_sizes) {
    std::mt19937 mt(time(nullptr));

    std::freopen("benchmark.csv", "w", stdout);
    std::cout << "message_size(bytes), key_size(bits), encrypt_time(ms), decrypt_time(ms)\n";
    for (int key_size : key_sizes) {
        unsigned char* key = (unsigned char*)calloc(key_size, sizeof(unsigned char));
        for (int i=0; i<key_size; i++) key[i] = mt() % 255;

        for (int message_size : message_sizes) {
            unsigned char* m = (unsigned char*)calloc(message_size, sizeof(unsigned char));
            for (int i=0; i<message_size; i++) m[i] = mt() % 255;
    
            size_t n_blocks = get_n_blocks(message_size);
            unsigned char* encrypted = (unsigned char*)calloc(BLOCK_SIZE*n_blocks, sizeof(unsigned char));
            unsigned char* decrypted = (unsigned char*)calloc(BLOCK_SIZE*n_blocks, sizeof(unsigned char));
    
            std::cout << message_size << "," << key_size * 8 << ",";
            {
                auto start = std::chrono::high_resolution_clock::now();
                encrypt(m, message_size, encrypted, key, key_size/16);
                auto end = std::chrono::high_resolution_clock::now();
                auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);                
                std::cout << duration.count() << ",";
            }

            {
                auto start = std::chrono::high_resolution_clock::now();
                decrypt(encrypted, message_size, decrypted, key, key_size/16);
                auto end = std::chrono::high_resolution_clock::now();
                auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);                
                std::cout << duration.count() << '\n';
            }
    
            free(m);
        }
        free(key);
    }
}

void cript_benchmark_parallel(std::vector<int> &key_sizes, std::vector<int> &message_sizes) {
    std::mt19937 mt(time(nullptr));

    std::freopen("benchmark_parallel.csv", "w", stdout);
    std::cout << "message_size(bytes), key_size(bits), encrypt_time(ms), decrypt_time(ms)\n";
    for (int key_size : key_sizes) {
        unsigned char* key = (unsigned char*)calloc(key_size, sizeof(unsigned char));
        
        for (int message_size : message_sizes) {
            for (int i=0; i<key_size; i++) key[i] = mt() % 255;

            unsigned char* m = (unsigned char*)calloc(message_size, sizeof(unsigned char));
            for (int i=0; i<message_size; i++) m[i] = mt() % 255;
    
            size_t n_blocks = get_n_blocks(message_size);
            unsigned char* encrypted = (unsigned char*)calloc(BLOCK_SIZE*n_blocks, sizeof(unsigned char));
            unsigned char* decrypted = (unsigned char*)calloc(BLOCK_SIZE*n_blocks, sizeof(unsigned char));
    
            std::cout << message_size << "," << key_size * 8 << ",";
            {
                auto start = std::chrono::high_resolution_clock::now();
                encrypt_parallel(m, message_size, encrypted, key, key_size/16);
                auto end = std::chrono::high_resolution_clock::now();
                auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);                
                std::cout << duration.count() << ",";
            }

            {
                auto start = std::chrono::high_resolution_clock::now();
                decrypt_parallel(encrypted, message_size, decrypted, key, key_size/16);
                auto end = std::chrono::high_resolution_clock::now();
                auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);                
                std::cout << duration.count() << '\n';
            }
    
            free(m);
        }
        free(key);
    }
}

#endif
