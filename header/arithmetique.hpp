#pragma once

#include <cstdint>
#include <stack>

namespace znz {

    /**
     * On choisi comme goupe fini cyclique d'ordre p premier Z/pZ
     * Puisque Z/pZ est muni d'uns structure d'Anneau naturel nous
     * élargissons les méthode de groupe à celle des anneau.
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

            Groupe(uint32_t radical, uint16_t generateur)
                :radical_(radical), generateur_(generateur) {};

            uint32_t somme(uint32_t a, uint32_t b);

            uint32_t opposé(uint32_t a);

            uint32_t produit(uint32_t a, uint32_t b);

            uint32_t inverse(uint32_t a);

            
    };

}