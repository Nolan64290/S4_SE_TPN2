# Gestionnaire d'un système de drones autonomes
---




## Description

Ce projet est une implémentation d'un système de gestion de drones autonomes en C utilisant les threads et les sémaphores.

## Compilation et exécution
### **1. Compilation**
Utilisez `make` pour compiler le projet :
```
make
```

### **2. Exécution**
Pour exécuter le programme, utilisez `./drone [liste des options]`
Pour afficher la liste des options :
```
./drone -h
ou
./drone --help
```

**Liste des options :**
- Afficher l'aide
- Modifier le quantum utilisé par le Round Robin
- Déterminer la politique d'ordonnancement des drones et ainsi leur nombre
- Définir le nombre maximal de colis que peut transporter un drone
- Spécifier l'odre des colis dans l'entrepot
- Faire un copie des logs du programme dans le fichier `log.txt` qui est réecrit à chaque nouvel appel avec l'option et qui est effacé par un `make clean`.

**Valeurs par défaut et maximum :**
|                     | DEFAUT       | MAXIMUM  |
|---------------------|--------------|----------|
| **Drone**           | 3            | 10       | 
| **Ordonnancement**  | fsf          | /        | 
| **Colis**           | 8 (55541232) | 50       | 
| **Capacité**        | 3            | 10       | 
| **Quantum**         | 1            | 10       |


## **Principe du système**
Une fois le programme lancé, il va afficher l'ordonnancement de chaque drone, la liste des colis et la charge maximal par drone.  
Ensuite il indiquera la destination de chacun des drones avant des les afficher avec les colis qui leur sont attribués.  

Ensuite c'est la partie livraison où l'on voit l'avancement de la livraison des drones jusqu'à que tous les colis soient livrés.

Si l'option `-l` ou `--log` est présente lors de l'exécution, alors un message s'affichera pour indiquer que les logs ont bien été écrit.

## **Description du code**
### **1. Les fichiers**

### **2. Fichier `main.c`**
- **main.c** - Programme principal
- **fonctions.c** - Fichier contenant toutes les fonctions techniques
- **affichage.c** - Fichier contenant toutes les fonctions d'affichage
- **projet.h** - Fichier contenant les define, les macros et les signatures de toutes les fonctions du programme permettant de lier les fichiers
- **makefile** - Fichier permettant d'automatiser la compilation du projet
- **log.txt** - Fichier de log qui sera créé si l'option `-l` ou `--log` est appelée

### **2. Fichier `affichage.c`**
- **Procédure `afficherAide()` :**  
Cette procédure affiche l'aide pour l'utilisation des options
- **Procédure `afficherDrone()` :**  
Cette procédure affiche un drone
- **Procédure `afficherDroneCharge()` :**  
Cette procédure affiche un drone chargé d'un coli
- **Procédure `afficherColis()` :**  
Cette procédure affiche un coli
- **Procédure `afficherColisCote()` :**  
Cette procédure affiche des colis côte à côte
- **Procédure `affichageLivraison()` :**  
Cette procédure gère l'affichage des livraisons
- **Procédure `afficherLivraisons()` :**  
Cette procédure gère l'affichage des livraisons

### **2. Fichier `fonction.c`**
- **Procédure `chargement()` :**  
Cette procédure permet de charger les drones de colis
- **Procédure `calculerCouts()` :**  
Cette procédure permet de calculer le coût nécessaire pour aller d'une zone à l'autre
- **Fonction `selectionDestinationFCFS()` :**  
Cette fonction permet de déterminer l'ordre des livraison en FCFS
- **Fonction `selectionDestinationSJF()` :**  
Cette fonction permet de déterminer l'odre des livraison en SJF
- **Procédure `selectionLivraison()` :**  
Cette procédure permet de choisir la livraison à utiliser
- **Procédure `miseAJourCharge()` :**  
Cette procédure permet de mettre à jour les colis chargés dans un drone
- **Procédure `gestionDrone()` :**  
Cette procédure permet de gérer les drones
- **Procédure `lancement()` :**  
Cette procédure permet d'initialiser les drones et les destination avant de lancer le système de livraison
- **Procédure `verifArguments()` :**  
Cette procédure permet de vérifier les options qui sont données en entrée du programme, de vérifier qu'elles soient correctes et appliquées au programme

## **Auteurs**
Ce projet a été réalisé par :
>- **CAZENAVE Victor**
>- **CASTERAN Nolan**
  
---