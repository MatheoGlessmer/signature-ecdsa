#include <cstdint>
#include <cassert>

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
        : a_(a % G.Ordre()) , b_(b % G.Ordre()), G_(G) {
            uint32_t a3 = G.produit(G.produit(a,a), a);
            uint32_t b2 = G.produit(b,b);
            // delta_ = 4*a^3 + 27*b^2
            delta_ = G.somme(
                G.produit(4,a3),
                G.produit(27,b2)
            );
        };

    bool FonctionCourbe::est_singuliere() {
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

    uint32_t FonctionCourbe::getA() {
        return a_;
    }

    uint32_t FonctionCourbe::getB() {
        return b_;
    }

    /**
     * ======= Courbe Elliptique =======
     */


    CourbeElliptique::CourbeElliptique(znz::Groupe G1, znz::Groupe G2, FonctionCourbe fonction)
        : G1_(G1) , G2_(G2), courbe_(fonction), generateur_(CE::Point(G1.Gen(), G2.Gen(), G1)) {
        assert(G1.Ordre() == G2.Ordre());
        assert(!fonction.est_singuliere());
    };

         
    bool CourbeElliptique::appartient(Point P){
        uint32_t y2 = G1_.produit(P.getY(), P.getY());
        uint32_t fx = courbe_.evaluer(P.getX());

        return y2 == fx || P.est_O();
    };

    Point CourbeElliptique::somme(Point P, Point Q){

        if(P.est_O()) return Q;
        if(Q.est_O()) return P;

        uint32_t px = P.getX();
        uint32_t qx = Q.getX();

        if( px != qx ){

            uint32_t py = P.getY();
            uint32_t qy = Q.getY();

            uint32_t numerateur = G1_.somme(qy, G1_.oppose(py)); // qy - py
            uint32_t denominateur = G1_.somme(qx, G1_.oppose(px)); // qx - px


            // lambda = (qy - py) /(qx - px)
            uint32_t lambda = G1_.produit(
                numerateur,
                G1_.inverse(denominateur)
            );

            uint32_t lambda2 = G1_.produit(lambda,lambda);

            // rx = lambda^2 - px - qx
            uint32_t rx = G1_.somme(
                lambda2,
                G1_.somme(
                    G1_.oppose(px),
                    G1_.oppose(qx)
                )
            );

            // lambda(px - rx) - py
            uint32_t ry = G1_.somme(
                // lambda(px - rx)
                G1_.produit(
                    lambda,
                    // px - rx
                    G1_.somme(
                        px,
                        G1_.oppose(rx)
                    )
                ),
                G1_.oppose(py)
            );


            return CE::Point(rx,ry, G1_);

        } else {
            /**
             * Seulement deux issue possible. Q = P ou Q = -P puisque qy^2 = py^2
             */

            uint32_t py = P.getY();
            uint32_t qy = Q.getY();

            if(py == G1_.oppose(qy)){
                // P - P = 0
                return CE::Point();
            } else {

                // numerateur = 3px^2 + a
                uint32_t numerateur = G1_.somme(
                    G1_.produit(
                        3,
                        G1_.puissance(px,2)
                    ),
                    getFonc().getA()
                );

                //denominateur = 2py
                uint32_t denominateur = G1_.produit(2,py);

                // lambda = (3px^2  a) /(2py)
                uint32_t lambda = G1_.produit(
                    numerateur,
                    G1_.inverse(denominateur)
                );

                uint32_t lambda2 = G1_.produit(lambda,lambda);

                // rx = lambda^2 - 2px
                uint32_t rx = G1_.somme(
                    lambda2,
                    G1_.oppose(
                        G1_.produit(2,px)
                    )
                );

                // lambda(px - rx) - py
                uint32_t ry = G1_.somme(
                    // lambda(px - rx)
                    G1_.produit(
                        lambda,
                        // px - rx
                        G1_.somme(
                            px,
                            G1_.oppose(rx)
                        )
                    ),
                    G1_.oppose(py)
                );

                return CE::Point(rx,ry, G1_);
            }

        }
    };

    Point CourbeElliptique::inverse(Point P){
        if(P.est_O()) return P;

        return CE::Point(P.getX(), G1_.oppose(P.getY()), G1_);
    };

    Point CourbeElliptique::somme_itere(uint32_t k, Point P) {
        if(k == 0) return CE::Point();

        if(k % 2 == 1) {
            CE::Point P2 = somme(P,P);
            CE::Point Q = somme_itere(k/2,P2);
            return somme(P,Q);
        } else {
            CE::Point P2 = somme(P,P);
            CE::Point Q = somme_itere(k/2,P2);
            return Q;
        }
    }

    FonctionCourbe CourbeElliptique::getFonc(){
        return courbe_;
    }
}