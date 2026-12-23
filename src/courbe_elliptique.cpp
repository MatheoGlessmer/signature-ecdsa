#include <cstdint>

#include "arithmetique.hpp"
#include "courbe_elliptique.hpp"

namespace CE {

    /**
     * ======= POINT =======
     */
    Point::Point(uint32_t x, uint32_t y, znz::Groupe G)
        : x_(x) , y_(y), G_(G), est_O_(false) {};

    Point::Point(Point* P)
        : x_(P->getX()) , y_(P->getY()) , G_(P->getGroupe()), est_O_(P->est_O()) {};

    Point::Point()
        : x_(0) , y_(0), G_(znz::Groupe(0,0)) , est_O_(true) {};
    

    uint32_t Point::getX(){
        return x_;
    };

    uint32_t Point::getY(){
        return y_;
    };

    bool Point::est_O(){
        return est_O_;
    };

    znz::Groupe Point::getGroupe() {
        return G_;
    }


    /**
     * ======= FonctionCourbe ========
     */

    FonctionCourbe::FonctionCourbe(uint32_t a, uint32_t b, znz::Groupe G)
        : a_(a) , b_(b), G_(G) {
            uint32_t a3 = G.produit(G.produit(a,a), a);
            uint32_t b2 = G.produit(b,b);
            // delta_ = 4*a^3 + 27*b^2
            delta_ = G.somme(
                G.produit(4,a3),
                G.produit(27,b2)
            );
        };

    bool FonctionCourbe::est_singulière() {
        return delta_ == 0;
    }

    uint32_t FonctionCourbe::evaluer(uint32_t x) {
        uint32_t x3 = G_.produit(G_.produit(x,x),x);
        uint32_t ax = G_.produit(a_,x);
        // renvoir x^3 + ax + b
        return G_.somme(
            x3,
            G_.somme(ax,b_)
        );
    };


    
}