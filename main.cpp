#include <iostream>
#include <random>
#include <set>
#include "core_mpz.hpp"
#include "core_cript.hpp"
#include "cript.hpp"


int main() {
    std::mt19937 mt(125411123);
    unsigned char key[32]; std::fill_n(key, 32, 0);
    
    {
        for (int i=0; i<16; i++) key[i] = rand()%256;
        std::string mensagem = "lakjwndklajhsbdakwjdhbakwjda,wmdnalwjhealkwjdbkawdhgbawd";
        cript_demo((unsigned char*)(void*)mensagem.c_str(), mensagem.size(), key, 1);
    }

    {
        for (int i=0; i<32; i++) key[i] = rand()%256;
        std::string mensagem = "gato taylor";
        cript_demo((unsigned char*)(void*)mensagem.c_str(), mensagem.size(), key, 2);
    }

    {
        for (int i=0; i<16; i++) key[i] = 0;
        unsigned char empty[] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        cript_demo(empty, 16, key, 1);
    }

    // std::vector<int> key_sizes = { 16, 32 }; // in bytes
    // std::vector<int> message_sizes; // in bytes
    // for (int i=1; i<=1024*8; i++) message_sizes.push_back(i*32);

    // cript_benchmark(key_sizes, message_sizes);
    // cript_benchmark_parallel(key_sizes, message_sizes);
    return 0;
}
