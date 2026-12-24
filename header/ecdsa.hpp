#pragma once 

#include <cstdint>

#include "arithmetique.hpp"
#include "courbe_elliptique.hpp"

namespace ecdsa {

    typedef struct signature32_t {
        uint32_t r;
        uint32_t s;
    } signature32_t;

    class Cryptografeur {

       public:

            uint32_t _N_premier;
            uint32_t _p_premier;
            CE::CourbeElliptique _ce;

            /**
             * @brief constructeur par défaut
             * @post N_premier = 4294835173u
             * @post p_premier = 4294966177u
             * @post ce est la courbe de secp256k1 x^3 + 7
             * @post ce.G = (1, 832373061u)
             */
            Cryptografeur();

            /**
             * @brief Constructeur valué
             * @param p_premier un uint32_t
             * @param p_premier un uint32_t
             * @param ce une CE::CourbeElliptique
             * @pre p_premier est premier et N_premier et aussi premier
             * @pre ce est de cardinal N_premier
             */
            Cryptografeur(uint32_t N_premier, uint32_t p_premier, CE::CourbeElliptique ce);

            /**
             * @brief Méthode de la classe Cryptografeur permetant de signer un message via l'algorithme ECDSA
             * @param cle_privee uint32_t @pre doit être comprise entre 1 (inclus) et N_premier (exclus)
             * @param nonce uint32_t @pre doit être comprise entre 1 (inclus) et N_premier (exclus)
             * @param message uint32_t @pre doit être comprise entre 0 (inclus) et N_premier (exclus)
             * 
             * @return la signature du message
             */
            signature32_t signe(uint32_t cle_privee, uint32_t nonce, uint32_t message);

            /**
             * @brief fonction qui à une clé privée associe sa clé publique
             * @param cle_privee uint32_t
             * @pre cle_privee comprise entre 0 et N_premier
             * 
             * @return Q un point représentant la clé publique
             * @post Q = [cle_privee]G
             */
            CE::Point cle_public(uint32_t cle_privee);

            /**
             * @brief Méthode de la classe Cryptografeur permetant de verifier qu'une signature proviens bien du bon message
             * @param cle_publique CE::Point 
             * @param message uint32_t @pre doit être comprise entre 0 (inclus) et N_premier (exclus)
             * @param signature uin32_t @pre doit être comprise entre 0 (inclus) et N_premier (exclus)
             * 
             * @return true ssi message à été signé avec la clé privée associé à la clé publique entrée en paramètre.
             */
            bool verifie(CE::Point cle_publique, uint32_t message, signature32_t signature);
    };

}