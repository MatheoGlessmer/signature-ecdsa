# Visé du projet

Ce projet à pour but une étude d'un algorithme de cryptograpie à la mains. J'ai donc d'abords étudié mathématiquement par l'intermediaire d'un petit problème de math l'algorithme ECDSA. Ensuite j'ai fait produire par Claude un Guide d'implémentation, qui me dirige sans jamais me produire aucun code. ENfin j'implémente à la main l'algorithme, les méthode d'attaque étudier dans le sujet mathématique ainsi que les simulation de colision de nonce.

**Pourquoi ne pas vibe coder ?**
Je ne suis pas en principe fermé au nouveau outil. Mais en tant qu'étudiant je pars du principe que ma maitrise de l'IA proviens de ma maitrise de concepte fondammentaux (d'ou le sujet théorique) ainsi que de ma capacité à pouvoir relire rapidement le code produit. Et pour cela il n'y à pas de secret il faut produire du code. Une partie *Ingénieur X IA* sera peut être ajouter à ce petit projet.

---
# Arithmetique.hpp

L'algorithme de cryptographie par courbe élliptique exploite l'arithmétique des groupe acyclique d'ordre premier. Dans cette implémentation le choix de considéré un tel groupe comme étant Z/pZ facilite le travail et permet l'extention du groupe en tant qu'anneau et que corps.

Une classe *Groupe* contient deux élément un ordre et un élément générateur qui nous servirons plus tard.

---