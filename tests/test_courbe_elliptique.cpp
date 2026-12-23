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
        CHECK(f1_G1.est_singuliere());
    };

    SUBCASE("a=2 & b = 2 non singlière sur Z/17Z"){
        CHECK(!f2_G1.est_singuliere());
    };

    SUBCASE("a=14 & b = 2 non singlière sur Z/7Z"){
        CHECK(!f1_G2.est_singuliere());
    };

    SUBCASE("a=2 & b = 2 singlière sur Z/7Z"){
        CHECK(f2_G2.est_singuliere());
    };
};

TEST_CASE("Appartenance à une courbe elliptique"){
    znz::Groupe G1 = znz::Groupe(17,5);
    znz::Groupe G2 = znz::Groupe(17,1);

    CE::FonctionCourbe fonction = CE::FonctionCourbe(2,2,G1);

    CE::CourbeElliptique courbe = CE::CourbeElliptique(G1, G2, fonction);


    CE::Point p1 = CE::Point(5,1,G1);
    CE::Point p2 = CE::Point(5,2,G1);

    CE::Point O = CE::Point();

    SUBCASE("G = (5,1)"){
        CHECK(courbe.appartient(p1));
    }

    SUBCASE("H = (5,2) n'est pas dans la courbe"){
        CHECK(!courbe.appartient(p2));
    }

    SUBCASE("O dans la courbe"){
        CHECK(courbe.appartient(O));
    };
};

static bool egalite_de_point(CE::Point P, CE::Point Q){
    if(P.est_O()) return Q.est_O();
    return !Q.est_O() && P.getX() == Q.getX() && P.getY() == Q.getY();
}

TEST_CASE("Le helper distingue deux points différents"){
    znz::Groupe G = znz::Groupe(17,5);
    CHECK(!egalite_de_point(CE::Point(5,1,G), CE::Point(6,3,G)));
}

TEST_CASE("Somme de point") {
    znz::Groupe G1 = znz::Groupe(17,5);
    znz::Groupe G2 = znz::Groupe(17,1);

    CE::FonctionCourbe fonction = CE::FonctionCourbe(2,2,G1);

    CE::CourbeElliptique courbe = CE::CourbeElliptique(G1, G2, fonction);

    CE::Point g1 = CE::Point(5,1,G1);
    CE::Point g2 = CE::Point(6,3,G1);
    CE::Point g13 = CE::Point(16,4,G1);
    CE::Point g14 = CE::Point(9,1,G1);

    SUBCASE("G + G = [2]G"){
        CHECK(egalite_de_point(courbe.somme(g1,g1),g2));
    };

    SUBCASE("G + [13]G = [14]G"){
        CHECK(egalite_de_point(courbe.somme(g1,g13),g14));
    };
};

TEST_CASE("Inverse de point") {
    znz::Groupe G1 = znz::Groupe(17,5);
    znz::Groupe G2 = znz::Groupe(17,1);

    CE::FonctionCourbe fonction = CE::FonctionCourbe(2,2,G1);

    CE::CourbeElliptique courbe = CE::CourbeElliptique(G1, G2, fonction);

    CE::Point g1 = CE::Point(5,1,G1);
    CE::Point g7 = CE::Point(0,6,G1);

    CE::Point g18 = CE::Point(5,16,G1);
    CE::Point g12 = CE::Point(0,11,G1);

    CE::Point O = CE::Point();

    SUBCASE("-G = [18]G"){
        CHECK(egalite_de_point(courbe.inverse(g1),g18));
    };

    SUBCASE("-[7]G = [12]G"){
        CHECK(egalite_de_point(courbe.inverse(g7),g12));
    };

    SUBCASE("P + -P = 0"){
        CHECK(
            egalite_de_point(
                courbe.somme(g1,courbe.inverse(g1)),
            O
            )
        );
    }

    SUBCASE("-0 = 0"){
        CHECK(
            egalite_de_point(
                courbe.inverse(O),
            O
            )
        );
    }
};

TEST_CASE("somme itéré"){
    znz::Groupe G1 = znz::Groupe(17,5);
    znz::Groupe G2 = znz::Groupe(17,1);

    CE::FonctionCourbe fonction = CE::FonctionCourbe(2,2,G1);

    CE::CourbeElliptique courbe = CE::CourbeElliptique(G1, G2, fonction);

    CE::Point g1 = CE::Point(5,1,G1);
    CE::Point g9 = CE::Point(7,6,G1);
    CE::Point g13 = CE::Point(16,4,G1);
    CE::Point g18 = CE::Point(5,16,G1);

    SUBCASE("[9]G"){
        CHECK(
            egalite_de_point(
                g9,
                courbe.somme_itere(9,g1)
            )
        );
    };

    SUBCASE("[13]G"){
        CHECK(
            egalite_de_point(
                g13,
                courbe.somme_itere(13,g1)
            )
        );
    };

    SUBCASE("[18]G"){
        CHECK(
            egalite_de_point(
                g18,
                courbe.somme_itere(18,g1)
            )
        );
    };


};