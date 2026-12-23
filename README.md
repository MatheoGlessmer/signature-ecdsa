# Visé du projet

Ce projet a pour but une étude d'un algorithme de cryptograpie à la mains. J'ai donc d'abords étudié mathématiquement par l'intermediaire d'un petit problème de math l'algorithme ECDSA. Ensuite j'ai fait produire par Claude un Guide d'implémentation, qui me dirige sans jamais me produire aucun code. Enfin j'implémente à la main l'algorithme, les méthodes d'attaque étudié dans le sujet mathématique ainsi que les simulations de colision de nonce.

**Pourquoi ne pas vibe coder ?**
Je ne suis pas en principe fermé aux nouveaux outils. Mais en tant qu'étudiant je pars du principe que ma maitrise de l'IA proviens de ma maitrise des concèptes fondamentaux (d'ou le sujet théorique) ainsi que de ma capacité à pouvoir relire rapidement le code produit. Pour cela il n'y a pas de secret il faut produire du code. Une partie *Ingénieur X IA* sera peut être ajouter à ce petit projet.

---
# Arithmetique.hpp

L'algorithme de cryptographie par courbe elliptique exploite l'arithmétique des groupes acycliques d'ordre premier. Dans cette implémentation le choix de considérer un tel groupe comme étant Z/pZ facilite le travail et permet l'extention du groupe en tant qu'anneau et que corps.

Une classe *Groupe* contient deux élément un ordre et un élément générateur qui nous servirons plus tard.

---

# Courbe_Elliptique.hpp

Ce header ajoute un namespace *CE* pour Courbe Elliptique qui implémente trois classes qui nous servent à représenter le groupe induit par un courbe elliptique sur un corps de caractéristique fini première.

Une classe *Point* represente les point de Fp^2 ainsi que le point infini
Une classe *FonctionCourbe* qui encapsule le polinome de degrès 3 induisant la courbe elliptique
Une classe *CourbeElliptique* qui représente le groupe des points de la courbe dans Fp^2

---