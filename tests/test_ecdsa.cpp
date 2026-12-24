#include <cstdint>

#include "doctest.h"
#include "arithmetique.hpp"
#include "courbe_elliptique.hpp"
#include "ecdsa.hpp"

static bool egalite_de_point(CE::Point P, CE::Point Q){
    if(P.est_O()) return Q.est_O();
    return !Q.est_O() && P.getX() == Q.getX() && P.getY() == Q.getY();
}

TEST_CASE("Constructeur"){

    SUBCASE("Constructeur par défaut"){
        ecdsa::Cryptografeur crypto = ecdsa::Cryptografeur();
        CHECK(crypto._N_premier == 4294835173u);
        CHECK(crypto._p_premier == 4294966177u);
        CHECK(crypto._ce.getFonc().getA() == 0);
        CHECK(crypto._ce.getFonc().getB() == 7);
        CHECK(egalite_de_point(crypto._ce.generateur_, CE::Point(1,832373061u, znz::Groupe(4294966177u,1))));
    };
    

    SUBCASE("Constructeur valué avec N et p premier"){
        
        uint32_t N = 19;
        uint32_t p = 17;

        znz::Groupe G1 = znz::Groupe(17,5);
        znz::Groupe G2 = znz::Groupe(17,1);

        CE::FonctionCourbe fonction = CE::FonctionCourbe(2,2,G1);

        CE::CourbeElliptique CE = CE::CourbeElliptique(G1, G2, fonction);

        ecdsa::Cryptografeur crypto = ecdsa::Cryptografeur(N,p,CE);

        CHECK(crypto._N_premier == 19);
        CHECK(crypto._p_premier == 17);
        CHECK(crypto._ce.getFonc().getA() == 2);
        CHECK(crypto._ce.getFonc().getB() == 2);
        CHECK(egalite_de_point(crypto._ce.generateur_, CE::Point(5,1, znz::Groupe(17,1))));

    };
}

bool meme_signature(ecdsa::signature32_t sig1, ecdsa::signature32_t sig2){
    return sig1.r == sig2.r && sig1.s == sig2.s;
}

TEST_CASE("signature") {

    uint32_t N = 19;
    uint32_t p = 17;

    znz::Groupe G1 = znz::Groupe(17,5);
    znz::Groupe G2 = znz::Groupe(17,1);

    CE::FonctionCourbe fonction = CE::FonctionCourbe(2,2,G1);

    CE::CourbeElliptique CE = CE::CourbeElliptique(G1, G2, fonction);

    ecdsa::Cryptografeur crypto = ecdsa::Cryptografeur(N,p,CE);


    SUBCASE("Sur F17 d = 11, k = 8"){

        uint32_t d = 11;
        uint32_t k = 8;

        ecdsa::signature32_t signature[19] = {
            {13,6},
            {13,18},
            {13,11},
            {13,4},
            {13,16},
            {13,9},
            {13,2},
            {13,14},
            {13,7},
            {0,0},
            {13,12},
            {13,5},
            {13,17},
            {13,10},
            {13,3},
            {13,15},
            {13,8},
            {13,1},
            {13,13}
        };

        ecdsa::signature32_t sig;

        for(uint32_t z = 0; z < N; z++){
            sig = crypto.signe(d,k,z);
            CHECK(meme_signature(sig,signature[z]));
        }
    };

    SUBCASE("Sur F17 d = 11, k = 7 => r = 0"){

        uint32_t d = 11;
        uint32_t k = 8;

        ecdsa::signature32_t sig0 = {0,0};

        ecdsa::signature32_t sig;

        for(uint32_t z = 0; z < N; z++){
            sig = crypto.signe(d,k,z);
            CHECK(meme_signature(sig,sig0));
        }
    };

    SUBCASE("Sur F17 d = 11, k = 3"){

        uint32_t d = 11;
        uint32_t k = 3;

        ecdsa::signature32_t signature[19] = {
            {10,5},
            {10,18},
            {10,12},
            {10,6},
            {0,0},
            {10,13},
            {10,7},
            {10,1},
            {10,14},
            {10,8},
            {10,2},
            {10,15},
            {10,9},
            {10,3},
            {10,16},
            {10,10},
            {10,4},
            {10,17},
            {10,11}
        };

        ecdsa::signature32_t sig;

        for(uint32_t z = 0; z < N; z++){
            sig = crypto.signe(d,k,z);
            CHECK(meme_signature(sig,signature[z]));
        }
    };

    SUBCASE("Sur F17 d = 4, k = 10"){

        uint32_t d = 4;
        uint32_t k = 10;

        ecdsa::signature32_t signature[19] = {
            {7,18},
            {7,1},
            {7,3},
            {7,5},
            {7,7},
            {7,9},
            {7,11},
            {7,13},
            {7,15},
            {7,17},
            {0,0},
            {7,2},
            {7,4},
            {7,6},
            {7,8},
            {7,10},
            {7,12},
            {7,14},
            {7,16}
        };

        ecdsa::signature32_t sig;

        for(uint32_t z = 0; z < N; z++){
            sig = crypto.signe(d,k,z);
            CHECK(meme_signature(sig,signature[z]));
        }
    };

    ecdsa::Cryptografeur secp256k1 = ecdsa::Cryptografeur();

    SUBCASE("secp256k1 jouet"){
        ecdsa::signature32_t sig256 = secp256k1.signe(1234567,424242, 987654);
        CHECK(sig256.r == 2221622263u);
        CHECK(sig256.s == 1180961954u);
    };
    
}


TEST_CASE("couple clé publique / clé privée"){

    uint32_t N = 19;
    uint32_t p = 17;

    znz::Groupe G1 = znz::Groupe(17,5);
    znz::Groupe G2 = znz::Groupe(17,1);

    CE::Point G = CE::Point(5,1,G1);

    CE::FonctionCourbe fonction = CE::FonctionCourbe(2,2,G1);

    CE::CourbeElliptique CE = CE::CourbeElliptique(G1, G2, fonction);

    ecdsa::Cryptografeur crypto = ecdsa::Cryptografeur(N,p,CE);

    for(uint32_t d = 1; d < N; d++){
        CHECK(egalite_de_point(crypto.cle_public(d), CE.somme_itere(d,G)));
    }
}


TEST_CASE("Verification de signature"){
    uint32_t N = 19;
    uint32_t p = 17;

    znz::Groupe G1 = znz::Groupe(17,5);
    znz::Groupe G2 = znz::Groupe(17,1);

    CE::Point G = CE::Point(5,1,G1);

    CE::FonctionCourbe fonction = CE::FonctionCourbe(2,2,G1);

    CE::CourbeElliptique CE = CE::CourbeElliptique(G1, G2, fonction);

    ecdsa::Cryptografeur crypto = ecdsa::Cryptografeur(N,p,CE);

    CE::Point G_itere[18] = {
        CE.somme_itere(1,G),
        CE.somme_itere(2,G),
        CE.somme_itere(3,G),
        CE.somme_itere(4,G),
        CE.somme_itere(5,G),
        CE.somme_itere(6,G),
        CE.somme_itere(7,G),
        CE.somme_itere(8,G),
        CE.somme_itere(9,G),
        CE.somme_itere(10,G),
        CE.somme_itere(11,G),
        CE.somme_itere(12,G),
        CE.somme_itere(13,G),
        CE.somme_itere(14,G),
        CE.somme_itere(15,G),
        CE.somme_itere(16,G),
        CE.somme_itere(17,G),
        CE.somme_itere(18,G),
    };

    SUBCASE("Test exaustif sur F17 avec a=2 et b=2"){
        for(uint32_t k = 1 ; k < N; k++){
            // r non nul est donc clé potentiellement valide
            if(CE.somme_itere(k,G).getX() != 0){
                for(uint32_t d = 1; d < N; d++){
                    for(uint32_t z = 0; z < N; z++){
                        ecdsa::signature32_t sig = crypto.signe(d,k, z);
                        if(sig.s != 0) {
                            CHECK(crypto.verifie(G_itere[d], z, sig));
                        }
                    }
                    
                }
            }
            
        }
    };

    SUBCASE("Test non exaustif de mauvaise de fauce signature sur F17 avec a=2 et b=2"){
        uint64_t compte = 0;

        for(uint32_t k = 1 ; k < N; k++){
            // r non nul est donc clé potentiellement valide
            if(CE.somme_itere(k,G).getX() != 0){
                for(uint32_t d = 1; d < N; d++){
                    for(uint32_t z = 0; z < N; z++){
                        compte++;
                        ecdsa::signature32_t sig = crypto.signe(d,k, z);
                        // Ca permet de traité mois de cas 
                        if(compte%7 == 0){
                            if(sig.s > 0 && compte%2==0) {
                                sig.s--;
                                CHECK(!crypto.verifie(G_itere[d], z, sig));
                            }
                            if(sig.r > 0 && compte%2==1) {
                                sig.r--;
                                CHECK(!crypto.verifie(G_itere[d], z, sig));
                            }
                        }
                        
                    }
                    
                }
            }
            
        }
    };
}