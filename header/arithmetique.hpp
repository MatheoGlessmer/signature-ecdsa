#pragma once

#include <cstdint>
#include <stack>

namespace znz {

    /**
     * On choisi comme goupe fini cyclique d'ordre p premier Z/pZ
     * Puisque Z/pZ est muni d'une structure d'Anneau naturel nous
     * élargissons les méthodes de groupe à celle des anneaux.
     * 
     * puisque p est premier notre anneau est un corps
     * 
     * @pre radical premier
     * @pre generateur non congru à radical
     */

    class Groupe {

        private:
            uint32_t radical_;
            uint32_t generateur_;

            std::stack<int64_t> stackQ;

        public:

            /**
             * @brief Constructeur de la classe groupe
             * @param radical reprséente la cardinalité du groupe cyclique engéndré
             * @pre radical doit être premier
             * @param generateur represente un élément générateur du groupe cyclique
             * @pre generateur doit être premier avec radical. Donc compris entre 1 et radical -1.
             * @return un groupe cyclique d'ordre radical et de générateur generateur.
             */
            Groupe(uint32_t radical, uint16_t generateur)
                :radical_(radical), generateur_(generateur) {};


            /**
             * @brief Calcul la somme de deux élément du groupe
             * @param a une élément du groupe
             * @param b un autre éléent du groupe
             * @pre a et b sont compris entre 0 et radical - 1.
             * @return a + b
             */
            uint32_t somme(uint32_t a, uint32_t b);

            /** 
             * @brief calcul l'opposé d'un élément du groupe
             * @param a element dont on veux l'opposé
             * @return b tel que a+b = 0 [radical]
             */
            uint32_t opposé(uint32_t a);

            /**
             * @brief calcul le produit de deux élément du groupe considéré donc comme un anneau
             * @param a un élémenyt du groupe
             * @param b un autre élément du groupe
             * @pre a et b sont compris entre 0 et radical - 1.
             * @return c tel que ab = c [radical]
             * @post c compris entre 0 et radical - 1
             */
            uint32_t produit(uint32_t a, uint32_t b);

            /**
             * @brief calcul l'inverse des élément inversible du groupe considéré comme un anneau
             * @param a un élément du groupe
             * @pre a compris entre 1 et radical - 1
             * @return b tel que a*b = b*a = 1 [radical]
             * @post b compris entre 1 et radical - 1
             */
            uint32_t inverse(uint32_t a);

            /**
             * @brief calcul base^exp dans le groupe cyclique
             * @param base un élément du groupe qui sert de base à l'exponentiation
             * @param exp un entiers naturel servant d'exposant
             * @pre base compris entre 0 et radical - 1
             * @return c tel que base^exp = c [radical]
             * @post c compris entre 0 et radical - 1
             */
            uint32_t puissance(uint32_t base, uint32_t exp);
    };

}