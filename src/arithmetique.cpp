

#include <cstdlib>
#include <stack>

#include "arithmetique.hpp"

namespace znz {

    

    uint32_t Groupe::Ordre(){
        return ordre_;
    }

    uint32_t Groupe::Gen(){
        return generateur_;
    }

    uint32_t Groupe::somme(uint32_t a, uint32_t b){

        // Trié les entrée permet d'évité le cas où a + b = ordre mais on b < ordre - a
        uint32_t c = a < b ? b : a;
        uint32_t d = a < b ? a : b;

        return c < ordre_ - d ? c + d : d - (ordre_ - c) ;

    };

    uint32_t Groupe::oppose(uint32_t a){

        return a == 0 ? 0 : ordre_ - a ;

    };

    uint32_t Groupe::produit(uint32_t a, uint32_t b){

        uint64_t grand_a = (uint64_t)a;
        uint64_t grand_b = (uint64_t)b;

        uint64_t p = (uint64_t)ordre_;

        uint64_t prod_ab = grand_a * grand_b;
        uint64_t prod_ab_mod_p = prod_ab % p;

        uint32_t ab = (uint32_t)prod_ab_mod_p;

        return ab;

    };

    /**
     * @pre a inversible dans Z/pZ
     */
    uint32_t Groupe::inverse(uint32_t a){

        //si a == 1 le premier élément le la stack c'est ordre ce qui n'est pas très pertinant car l'algorithme doit 
        // s'arreté AVANT un reste de 1...
        if(a == 1) return 1;

        std::stack<int64_t> stackQ;
        int64_t nombre = (int64_t) ordre_;
        int64_t diviseur = (int64_t) a;
             
        int nombre_etape = 1;
        
        stackQ.push(
            nombre / diviseur
        );

        int64_t reste = nombre % diviseur;
                

        /**
         * Déssente de l'algoritme d'euclide
         */
        while(reste > 1){

            nombre = diviseur;
            diviseur = reste;

            stackQ.push(
                nombre / diviseur
            );

            reste = nombre % diviseur;
            nombre_etape++;
        }


        int64_t b_n_moins_1 = 1;
        int64_t b_n = stackQ.top();
        stackQ.pop();

        /**
         * Remonter de l'algoritme de euclide
         */
        while(!stackQ.empty()){
            int64_t b_n_plus_1 = stackQ.top() * b_n + b_n_moins_1;
            b_n_moins_1 = b_n;
            b_n = b_n_plus_1;
            stackQ.pop();
        }

        return nombre_etape % 2 == 1 ? ordre_ - (uint32_t) b_n : (uint32_t) b_n;

    };

    uint64_t exp_rapide(uint64_t a, uint64_t e, uint64_t r){

        if(e == 0) return 1;
        if(e == 1) return a;

        if(e % 2 == 1) {
            uint64_t b = exp_rapide((a*a) % r, e/2, r);
            return a * b % r;
        } else {
            uint64_t b = exp_rapide((a*a) % r, e/2, r);
            return b % r;
        }
    };

    uint32_t Groupe::puissance(uint32_t base, uint32_t exp){
        return (uint32_t) (exp_rapide(
                (uint64_t) base,
                (uint64_t) exp,
                (uint64_t) ordre_
            )
        );
    }

}