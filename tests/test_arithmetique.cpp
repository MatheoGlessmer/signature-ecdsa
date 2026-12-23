#include <cstdint>

#include "doctest.h"
#include "arithmetique.hpp"

TEST_CASE("Somme modulo 67"){
        znz::Groupe G = znz::Groupe(67,3);

        uint32_t a;
        uint32_t b;
        uint32_t a_p_b;

        SUBCASE("sans overflow"){
            a = 3;
            b = 47;
            a_p_b = G.somme(a,b);
            CHECK(a_p_b == 50);
        };

        SUBCASE("avec overflow"){
            a = 56;
            b = 47;
            a_p_b = G.somme(a,b);
            CHECK(a_p_b == 36);
        }
}


TEST_CASE("Oppose modulo 17 "){
    uint32_t p = 17;
    znz::Groupe G = znz::Groupe(p,3);

    uint32_t a;
    uint32_t b;

    for(uint32_t i = 0; i < p; i++){
        a = i;
        b = G.oppose(a);
        CHECK(G.somme(a,b) == 0);
    }
}
        



TEST_CASE("Produit modulo 67"){
    znz::Groupe G = znz::Groupe(67,3);

    uint32_t a;
    uint32_t b;
    uint32_t a_f_b;
        

    SUBCASE("sans overflow"){
        a = 13;
        b = 5;
        a_f_b = G.produit(a,b);
        CHECK(a_f_b == 65);
    };

    SUBCASE("avec overflow"){
        a = 14;
        b = 5;
        a_f_b = G.produit(a,b);
        CHECK(a_f_b == 3);
    };

}

TEST_CASE("Inverse modulo 17 "){
    uint32_t p = 17;
    znz::Groupe G = znz::Groupe(p,3);

    uint32_t a;
    uint32_t b;

    for(uint32_t i = 1; i < p; i++){
        CAPTURE(a);
        CAPTURE(b);
        a = i;
        b = G.inverse(a);
        CHECK(b < p);
        CHECK(G.produit(a,b) == 1);
    }
}


TEST_CASE("5 puissance 7 modulo 11"){
        znz::Groupe G = znz::Groupe(11,3);

        uint32_t a = 5;
        uint32_t b = 7;
        uint32_t a_exp_b = G.puissance(a,b);
        CHECK(a_exp_b == 3);
}