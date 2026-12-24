#pragma once

#include <cstdint>

#include "arithmetique.hpp"


/**
 * @namespace CE conserve tous ce qui attrait aux courbe elliptique
 */
namespace CE {


    /**
     * @class La classe point permet de stocker les points d'une courbe elliptique
     * @param x privé accèssible depuis un getter
     * @param y privé accessible depuis un getter
     * @param est_O privé accesible depuis un getter
     * @param G le groupe qui définit le produit cartesiens dans lequel est plongé le point.
     */
    class Point {

        private:
            uint32_t x_;
            uint32_t y_;

            znz::Groupe G_;

            bool est_O_;

        public:

            /**
             * @brief Construteur valué
             */
            Point(uint32_t x, uint32_t y, znz::Groupe G);
            /**
             * @brief construteur de copie
             */
            Point(Point* a_copier);
            /**
             * @brief constructeur par défaut.
             * @post le point construit est systématiquement O
             */
            Point();

            uint32_t getX();
            uint32_t getY();
            bool est_O();
            znz::Groupe getGroupe();

    };

    /**
     * @class La classe FonctionCourbe encapsule la représentation du polynome d'ordre 3 nécéssaire à la définition 
     * des courbes elliptiques
     * @param a un élément de G
     * @param b un element de G
     * @param G un groupe cyclique fini d'ordre premier
     * @param delta permet de savoir si la courbe est sindulière
     * 
     * @pre f(x) = x^3 + ax + b
     */
    class FonctionCourbe {

        private:
            uint32_t a_;
            uint32_t b_;

            uint32_t delta_;

            znz::Groupe G_;

        public:

            /**
             * @brief constructeur valué
             */
            FonctionCourbe(uint32_t a, uint32_t b, znz::Groupe G);

            /**
             * @brief permet de savoir si la courbe est singulière
             * @return S un bool 
             * @post S == true <=> delta == 0
             */
            bool est_singuliere();

            /**
             * @brief permet d'évaluer la valeur de la fonction en un point x
             * @return y un uint32_t
             * @post y = x^3 + ax + b
             */
            uint32_t evaluer(uint32_t x);

            uint32_t getA();
            uint32_t getB();
    };

    /**
     * @class CourbeElliptique encapsule le groupe fini cyclique de la courbe elliptique
     * @param G1 un groupe
     * @param G2
     * @pre G1 et G2 sont isomorphe mais de générateur non necessairement égaux
     * @param courbe une courbe elliptique
     * @pre courbe est non singulière Dans G1
     * @param generateur un point générateur de l'ensemble
     * @post generateur = (G1.generateur, G2.generateur)
     */
    class CourbeElliptique {
        /**
         * Sur 32 bit il y à 2^32 nombre différends, soit environs 2.3 * 10^14 couple possible
         * sur la courbe elliptique. Si tous les point n'en ferons pas partie il reste que stocker
         * tous les point de la courbe dans un conteneur peux peuser de quelques dizaine de Mo à
         * quelques dizaine de Go.
         * 
         * Une manière plus maline serait de stocker uniquement les générateurs. En l'occurence 
         * Z/pZ x Z/pZ est monogène fini il faut donc uniquement un unique génrateur.
         */


        private:
            znz::Groupe G1_;
            znz::Groupe G2_;

            FonctionCourbe courbe_;

            

        public:

            Point generateur_;

            /**
             * @brief constructeur valué
             * @param G1 un groupe
             * @param G2 un groupe 
             * @pre G1 et G2 sont isomorphe mais de générateur non necessairement égaux
             * @param courbe une courbe
             * @pre courbe est non singulière Dans G1
             */
            CourbeElliptique(znz::Groupe G1, znz::Groupe G2, FonctionCourbe courbe);



            /**
             * @brief un prédicat qui indique si un point appartient à la courbe elliptique
             */
            bool appartient(Point P);

            /**
             * @brief la loi additive du groupe
             */
            Point somme(Point P, Point Q);

            /**
             * @brief l'inverse d'un point dans le groupe
             */
            Point inverse(Point P);

            /**
             * @brief calcul de [k]P dans le groupe
             */
            Point somme_itere(uint32_t k, Point P);

            FonctionCourbe getFonc();
    };



}