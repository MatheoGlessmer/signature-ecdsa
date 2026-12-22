#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "arithmetique.hpp"

TEST_CASE("Somme modulo 67 sans overflow"){
        znz::Groupe G = znz::Groupe(67,3);

        uint32_t a = 3;
        uint32_t b = 47;
        uint32_t a_p_b = G.somme(a,b);
        CHECK(a_p_b == 50);
}

TEST_CASE("Somme modulo 67 avec overflow"){
        znz::Groupe G = znz::Groupe(67,3);

        uint32_t a = 56;
        uint32_t b = 47;
        uint32_t a_p_b = G.somme(a,b);
        CHECK(a_p_b == 36);
}

TEST_CASE("Oppose modulo 67 "){
        znz::Groupe G = znz::Groupe(67,3);

        uint32_t a = 3;
        uint32_t b = G.opposé(a);
        CHECK(b == 64);
}

TEST_CASE("x + opp(x) = 0 modulo 67 "){
        znz::Groupe G = znz::Groupe(67,3);

        uint32_t a = 3;
        uint32_t b = G.opposé(a);
        uint32_t a_p_b = G.somme(a,b);
        CHECK(a_p_b == 0);
}

TEST_CASE("Produit modulo 67 sans overflow"){
        znz::Groupe G = znz::Groupe(67,3);

        uint32_t a = 13;
        uint32_t b = 5;
        uint32_t a_f_b = G.produit(a,b);
        CHECK(a_f_b == 65);
}

TEST_CASE("Produit modulo 67 avec overflow"){
        znz::Groupe G = znz::Groupe(67,3);

        uint32_t a = 14;
        uint32_t b = 5;
        uint32_t a_f_b = G.produit(a,b);
        CHECK(a_f_b == 3);
}

TEST_CASE("inverse modulo 67"){
        znz::Groupe G = znz::Groupe(67,3);

        uint32_t a = 13;
        uint32_t b = G.inverse(a);
        CHECK(b == 31);
}

TEST_CASE("x * inv(x) = 1 modulo 67"){
        znz::Groupe G = znz::Groupe(67,3);

        uint32_t a = 13;
        uint32_t b = G.inverse(a);
        uint a_f_b = G.produit(a,b);
        CHECK(a_f_b == 1);
}

TEST_CASE("5 puissance 7 modulo 11"){
        znz::Groupe G = znz::Groupe(11,3);

        uint32_t a = 5;
        uint32_t b = 7;
        uint a_exp_b = G.puissance(a,b);
        CHECK(a_exp_b == 3);
}
