#include <cstdint>

#include "doctest.h"
#include "arithmetique.hpp"
#include "courbe_elliptique.hpp"

TEST_CASE("Test d'évaluation pour a=6 et b=7 dans Z/23Z"){

    znz::Groupe G = znz::Groupe(23,1);
    CE::FonctionCourbe fonction = CE::FonctionCourbe(6,7,G);

    SUBCASE("x=0 & f(x)=7"){
        uint32_t y = fonction.evaluer(0);
        CHECK(y == 7);
    }

    SUBCASE("x=15 & f(x)=22"){
        uint32_t y = fonction.evaluer(15);
        CHECK(y == 22);
    }

    SUBCASE("x=20 & f(x)=8"){
        uint32_t y = fonction.evaluer(20);
        CHECK(y == 8);
    }

    SUBCASE("x=7 & f(x)=1"){
        uint32_t y = fonction.evaluer(7);
        CHECK(y == 1);
    }

};

TEST_CASE("Test de singularité"){
    znz::Groupe G1 = znz::Groupe(17,1);
    znz::Groupe G2 = znz::Groupe(7,1);

    CE::FonctionCourbe f1_G1 = CE::FonctionCourbe(14,2,G1);
    CE::FonctionCourbe f1_G2 = CE::FonctionCourbe(14,2,G2);

    CE::FonctionCourbe f2_G1 = CE::FonctionCourbe(2,2,G1);
    CE::FonctionCourbe f2_G2 = CE::FonctionCourbe(2,2,G2);

    SUBCASE("a=14 & b = 2 singlière sur Z/17Z"){
        CHECK(f1_G1.est_singulière());
    };

    SUBCASE("a=2 & b = 2 non singlière sur Z/17Z"){
        CHECK(!f2_G1.est_singulière());
    };

    SUBCASE("a=14 & b = 2 non singlière sur Z/7Z"){
        CHECK(!f1_G2.est_singulière());
    };

    SUBCASE("a=2 & b = 2 singlière sur Z/7Z"){
        CHECK(f2_G2.est_singulière());
    };
};