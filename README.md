![MotoGuard UNSTIM](docs/assets/banner.jpeg)

# Modélisation d'un système de sécurisation de motos par démarrage biométrique avec alerte et supervision web

Travail réalisé dans le cadre du cours de **Génie logiciel**, dispensé par **Dr CAPO CHICHI Gilbert Médart Coffi**.

![MotoGuard](https://img.shields.io/badge/MotoGuard-UNSTIM-1f6feb)
![UML](https://img.shields.io/badge/UML-5_diagrammes-8250df)
![Tests](https://img.shields.io/badge/tests-10_groupes_valides-2ea043)
![Statut](https://img.shields.io/badge/statut-en_construction-orange)
![Licence](https://img.shields.io/badge/licence-MIT-green)

> En janvier 2025, **10 motos ont été volées** à l'UNSTIM. **MotoGuard UNSTIM** est un système qui rend le vol inutile. La moto ne démarre que pour son propriétaire grâce à son empreinte digitale, alerte en cas de tentative suspecte et se supervise depuis le web.

<!-- GIF ou vidéo de démonstration : ajouter docs/assets/demo.gif puis l'afficher ici -->

<p align="center">
  <img src="docs/assets/Moto%20sur%20le%20campus.jpeg" width="100%" alt="Moto équipée de MotoGuard UNSTIM sur le campus">
</p>

<p align="center">
  <a href="#schema-de-fonctionnement"><img src="docs/assets/schema-fonctionnement.png" width="32%" alt="Schéma de fonctionnement"></a>
  <a href="#matrice-risques"><img src="docs/assets/matrice-risques.png" width="32%" alt="Matrice des risques"></a>
  <a href="#modele-3d"><img src="3d/previews/exploded.png" width="32%" alt="Boîtiers en vue éclatée"></a>
</p>

---

## Le projet en 30 secondes

- **Problème** : 10 vols de moto enregistrés en janvier 2025 à l'UNSTIM
- **Initiative** : hackathon lancé par le président de l'association des étudiants
- **Solution** : démarrage biométrique par empreinte digitale, alerte à distance et supervision web
- **Objectif** : passer de 10 vols à 0

**Comment ça marche**

- Le propriétaire pose son doigt, et la moto démarre en moins de 2 secondes, même sans réseau
- Après 3 essais refusés, le démarrage reste verrouillé, le buzzer retentit et le propriétaire reçoit un SMS avec la position
- Si la moto est déplacée à l'arrêt, une alerte part aussi, car le vol peut se faire sans démarrer
- L'association gère les motos et les accès (propriétaires, invités) depuis une application web

---

<a id="sommaire"></a>

## Sommaire

- [Contexte, mots-clés et thème](#mots-cles-et-themes)
- [Analyse des risques](#analyse-des-risques)
  - [Registre des risques](#registre-risques)
  - [Matrice des risques](#matrice-risques)
- [Composants et rôles](#composants-et-roles)
- [Schéma de fonctionnement](#schema-de-fonctionnement)
- [Scénarios pratiques](#scenarios-pratiques)
- [Les 5 diagrammes](#diagrammes)
  - [Cas d'utilisation](#cas-utilisation)
  - [Classes](#classes)
  - [Composants](#composants)
  - [Séquence](#sequence)
  - [Activités](#activites)
- [Modèle 3D des boîtiers](#modele-3d)
- [Matériel et coût](#materiel-et-cout)
- [Prototype et tests](#prototype)
- [Limites et perspectives](#limites-et-perspectives)
- [Bonus](#bonus)
- [Structure du dépôt](#structure-du-depot)
- [Contexte et auteur](#contexte-et-auteur)

**Parcours conseillés**

- **2 minutes** : « Le projet en 30 secondes », puis les [diagrammes](#diagrammes)
- **10 minutes** : le [schéma de fonctionnement](#schema-de-fonctionnement), les [scénarios](#scenarios-pratiques) et le [modèle 3D](#modele-3d)
- **Lecture complète** : tout le document, dans l'ordre

> [!WARNING]
> Je vous prie d'avoir une connexion internet stable afin de mieux charger les diagrammes mermaid directement ici.

Tous nos diagrammes sont accessibles ici : [Lien Lucid](https://lucid.app/lucidchart/7b467e08-7be7-4c60-9547-f9f50d681b74/edit)

---

<a id="mots-cles-et-themes"></a>

## Mots-clés et thèmes

<a id="mots-cles"></a>

### Les mots-clés du contexte

L'énoncé rapporte que l'UNSTIM a enregistré 10 cas de vol de moto en janvier 2025, et que le président de l'association des étudiants a lancé un hackathon pour sécuriser les motos grâce à un démarrage biométrique.

Les mots-clés relevés, par famille :

- **Lieu et acteurs** : UNSTIM, association des étudiants, président
- **Faits** : janvier 2025, 10 cas, vol, moto
- **Démarche** : réflexion, hackathon, projet, analyse complète des risques
- **Solution attendue** : sécurisation, démarrage, biométrique
- **Livrables** : modèles (cas d'utilisation, classes, séquence, composants, activités)

<a id="vocabulaire-themes"></a>

### Du vocabulaire aux thèmes

Chaque mot-clé ouvre des idées de conception :

- **Vol, 10 cas** : prévention, dissuasion, alerte, traçabilité, localisation
- **Démarrage** : contrôle de l'allumage, relais, moteur
- **Biométrique** : empreinte digitale, reconnaissance faciale, iris, voix, enrôlement, gabarit, authentification
- **Association des étudiants, UNSTIM** : plusieurs motos et plusieurs utilisateurs, administration, supervision, prêts de moto
- **Hackathon, projet** : solution réalisable rapidement, à faible coût, avec un prototype
- **Analyse des risques** : menaces, vulnérabilités, mesures de protection

Trois questions structurent alors les thèmes possibles :

- Quelle biométrie utiliser ?
- Où se prend la décision d'accès (sur la moto, sur un téléphone, sur un serveur) ?
- Quel niveau de supervision offrir à l'association ?

<a id="themes-possibles"></a>

### Les thèmes possibles

##### Thème A

**Modélisation d'un système de démarrage de moto par empreinte digitale**

- Un capteur embarqué lit l'empreinte du conducteur et autorise l'allumage
- Atouts, solution simple, peu coûteuse et technologiquement mûre
- Limites, aucune alerte, aucun suivi et aucune supervision

##### Thème B

**Modélisation d'un système de démarrage de moto par reconnaissance faciale**

- Une caméra embarquée identifie le visage du conducteur
- Atouts, aucun contact avec un capteur
- Limites, sensibilité à la lumière, à la poussière et au casque, coût et consommation plus élevés

##### Thème C

**Modélisation d'un système de déverrouillage de moto par téléphone en Bluetooth**

- Le téléphone du propriétaire déverrouille la moto à proximité
- Atouts, aucun capteur biométrique à installer
- Limites, ne respecte pas l'énoncé, puisque le démarrage n'est pas biométrique, et un téléphone volé ouvre la moto

##### Thème D

**Modélisation d'un système de sécurisation de motos par démarrage biométrique avec alerte et supervision web**

- L'empreinte autorise le démarrage, le module alerte en cas de tentative suspecte, et une application web supervise l'ensemble
- Atouts, répond à l'énoncé, dissuade, permet la traçabilité et la gestion de plusieurs motos
- Limites, plus de composants à concevoir et à tester

<a id="choix-theme"></a>
### Choix du thème
 
**Thème retenu**
 
> **Modélisation d'un système de sécurisation de motos par démarrage biométrique avec alerte et supervision web**
 
Raisons du choix :
 
- Il respecte l'énoncé, puisque le démarrage est biométrique
- L'alerte et la position GPS dissuadent et facilitent la récupération d'une moto volée
- La supervision web répond au besoin de l'association, qui gère plusieurs motos et plusieurs utilisateurs
- Il fournit assez de matière pour les cinq diagrammes demandés
- Il peut évoluer, par exemple vers un tableau de bord statistique
 
[↑ Retour au sommaire](#sommaire)

---

<a id="analyse-des-risques"></a>

## Analyse des risques

<a id="methode-risques"></a>

### Méthode et échelles

La démarche suit cinq étapes classiques :

1. Identifier les actifs à protéger
2. Identifier les menaces et les vulnérabilités
3. Évaluer la gravité et la probabilité de chaque risque
4. Définir les mesures de protection
5. Réévaluer le risque résiduel

**Actifs à protéger**

- La moto
- Le module biométrique et le relais d'allumage
- Les données biométriques
- Les comptes et les autorisations
- Le serveur et l'API
- La sécurité du conducteur
- La vie privée des étudiants

**Échelle de gravité**

- 1, mineure : gêne sans conséquence durable
- 2, modérée : indisponibilité temporaire du service
- 3, majeure : perte de protection ou de données non sensibles
- 4, critique : vol de la moto, fuite de données biométriques ou danger pour le conducteur

**Échelle de probabilité**

- 1, rare : exige des moyens ou une préparation importants
- 2, possible : peut arriver, mais demande une préparation
- 3, probable : à la portée d'un voleur opportuniste
- 4, très probable : se produira régulièrement en usage normal

**Niveaux de risque** (score = gravité × probabilité)

- Faible, de 1 à 3
- Moyen, de 4 à 6
- Élevé, de 8 à 9
- Critique, de 12 à 16

<a id="registre-risques"></a>

### Registre des risques
 
Chaque risque est évalué avant et après les mesures de protection. Le score est le produit $G \times P$ de la gravité par la probabilité, et il donne le niveau selon les échelles de la méthode.
 
| ID | Risque et actif concerné | Vulnérabilité | Avant les mesures | Mesures de protection | Après les mesures |
|:--:|:--|:--|:--:|:--|:--:|
| **R1** | **Contournement du module par câblage direct de l'allumage**<br>*Actif concerné :* Moto et relais d'allumage | Fils d'allumage accessibles sous la selle ou le réservoir | Gravité 4, probabilité 3<br>$4 \times 3 = 12$<br>**Critique** | • Relais monté en série sur le circuit d'allumage, avec une seconde coupure sur le démarreur<br>• Câblage dissimulé dans la gaine d'origine de la moto<br>• Boîtier scellé, vis inviolables et contact d'ouverture qui déclenche une alerte<br>• Alerte avec position GPS, qui facilite la récupération de la moto | Gravité 3, probabilité 2<br>$3 \times 2 = 6$<br>**Moyen**<br><br>*La gravité baisse parce que l'alerte et la position permettent de retrouver la moto.* |
| **R2** | **Arrachage ou destruction du module**<br>*Actif concerné :* Module biométrique | Boîtier accessible ou fixation visible | Gravité 3, probabilité 3<br>$3 \times 3 = 9$<br>**Élevé** | • Boîtier discret, placé dans une zone peu accessible<br>• Batterie de secours qui permet d'envoyer une alerte au moment de la coupure d'alimentation<br>• Surveillance du signal régulier du module côté serveur, une absence prolongée déclenche une alerte | Gravité 3, probabilité 2<br>$3 \times 2 = 6$<br>**Moyen** |
| **R3** | **Fausse empreinte (reproduction du doigt du propriétaire)**<br>*Actif concerné :* Authentification | Capteur dont la détection du doigt vivant est limitée | Gravité 4, probabilité 1<br>$4 \times 1 = 4$<br>**Moyen** | • Capteur capacitif plutôt qu'optique<br>• Seuil de correspondance exigeant<br>• Limitation à 3 essais puis alerte | Gravité 4, probabilité 1<br>$4 \times 1 = 4$<br>**Moyen**<br><br>*Risque accepté. L'attaque exige l'empreinte du propriétaire, du matériel et de la préparation.* |
| **R4** | **Vol de la base d'empreintes**<br>*Actif concerné :* Données biométriques | Copie des modèles depuis le serveur ou le module | Gravité 4, probabilité 2<br>$4 \times 2 = 8$<br>**Élevé** | • Modèles conservés uniquement dans le capteur, non exportables<br>• Le serveur ne reçoit que le numéro d'emplacement du modèle<br>• Aucune image d'empreinte stockée ni transmise | Gravité 2, probabilité 1<br>$2 \times 1 = 2$<br>**Faible**<br><br>*La gravité baisse parce que le serveur ne contient rien d'exploitable.* |
| **R5** | **Faux rejets du propriétaire**<br>*Actif concerné :* Disponibilité du service | Doigt mouillé, poussiéreux, blessé ou peau sèche pendant l'harmattan | Gravité 2, probabilité 4<br>$2 \times 4 = 8$<br>**Élevé** | • Enrôlement de 2 doigts par personne, avec 3 captures par doigt<br>• Retour visuel immédiat par la LED<br>• Mode secours par code temporaire (scénario 5) | Gravité 2, probabilité 2<br>$2 \times 2 = 4$<br>**Moyen** |
| **R6** | **Faux acceptés (une autre personne est reconnue)**<br>*Actif concerné :* Authentification | Seuil de décision trop permissif | Gravité 4, probabilité 1<br>$4 \times 1 = 4$<br>**Moyen** | • Seuil de correspondance exigeant<br>• Objectif de taux de fausses acceptations (FAR) très bas, vérifié à la recette sur plusieurs doigts | Gravité 4, probabilité 1<br>$4 \times 1 = 4$<br>**Moyen**<br><br>*Risque accepté, sa probabilité est rare.* |
| **R7** | **Brouillage ou indisponibilité du réseau GSM**<br>*Actif concerné :* Alertes | Dépendance au réseau pour prévenir le propriétaire | Gravité 3, probabilité 3<br>$3 \times 3 = 9$<br>**Élevé** | • Décision d'accès prise localement, sans réseau<br>• Alarme sonore locale<br>• Événements mis en file d'attente et envoyés au retour du réseau<br>• Perte de signal signalée à la reconnexion | Gravité 2, probabilité 2<br>$2 \times 2 = 4$<br>**Moyen** |
| **R8** | **Attaque sur l'API (accès non autorisé, rejeu de requêtes)**<br>*Actif concerné :* Serveur et API | Points d'accès exposés sur Internet | Gravité 3, probabilité 2<br>$3 \times 2 = 6$<br>**Moyen** | • HTTPS obligatoire<br>• Clé unique par module et jetons à durée limitée<br>• Validation des entrées et limitation du nombre de requêtes | Gravité 3, probabilité 1<br>$3 \times 1 = 3$<br>**Faible** |
| **R9** | **Compromission d'un compte administrateur**<br>*Actif concerné :* Comptes et autorisations | Mot de passe faible ou partagé | Gravité 4, probabilité 2<br>$4 \times 2 = 8$<br>**Élevé** | • Mots de passe robustes et double authentification<br>• Droits limités selon le rôle<br>• Journal d'audit et expiration des sessions | Gravité 4, probabilité 1<br>$4 \times 1 = 4$<br>**Moyen**<br><br>*Risque accepté, sa probabilité devient rare.* |
| **R10** | **Décharge ou panne de la batterie**<br>*Actif concerné :* Alimentation | Dépendance à la batterie de la moto | Gravité 2, probabilité 3<br>$2 \times 3 = 6$<br>**Moyen** | • Batterie de secours dans le boîtier<br>• Alerte de niveau bas<br>• Mode veille à faible consommation | Gravité 2, probabilité 1<br>$2 \times 1 = 2$<br>**Faible** |
| **R11** | **Coupure du moteur en roulant**<br>*Actif concerné :* Sécurité du conducteur | Défaut logiciel ou perte d'alimentation du module pendant la conduite | Gravité 4, probabilité 2<br>$4 \times 2 = 8$<br>**Élevé** | • Relais bistable, qui garde son état même sans alimentation<br>• Le module commande le relais uniquement avant le démarrage, jamais moteur en marche<br>• Chien de garde (watchdog) conçu pour ne jamais ouvrir le relais<br>• Tests de non-régression sur ce comportement avant chaque version | Gravité 4, probabilité 1<br>$4 \times 1 = 4$<br>**Moyen**<br><br>*Risque accepté. Sa gravité reste maximale, donc ce point fait l'objet de tests prioritaires* |
| **R12** | **Atteinte à la vie privée (biométrie et localisation)**<br>*Actif concerné :* Données personnelles | Collecte de données sensibles sur des étudiants | Gravité 3, probabilité 2<br>$3 \times 2 = 6$<br>**Moyen** | • Consentement écrit avant l'enrôlement<br>• Collecte minimale, sans image d'empreinte et avec une localisation limitée aux alertes<br>• Durée de conservation limitée et retrait possible à tout moment par révocation<br>• Conformité avec la loi béninoise sur la protection des données personnelles | Gravité 2, probabilité 1<br>$2 \times 1 = 2$<br>**Faible** |
| **R13** | **Moto emportée sans être démarrée**<br>*Actif concerné :* Moto | Déplacement à la main ou chargement dans un véhicule | Gravité 4, probabilité 3<br>$4 \times 3 = 12$<br>**Critique** | • Accéléromètre qui détecte le déplacement à l'arrêt, pré-alarme puis alerte<br>• Suivi de la position GPS pendant le déplacement<br>• Recommandation d'un antivol mécanique complémentaire | Gravité 3, probabilité 2<br>$3 \times 2 = 6$<br>**Moyen**<br><br>*Le démarrage biométrique n'empêche pas ce vol. Seule la détection de mouvement et la localisation y répondent..* |

### Matrice des risques

[![Matrice des risques avant et après les mesures](docs/assets/matrice-risques.png)](docs/assets/matrice-risques.png)

**Avant les mesures**

- 2 risques critiques : R1 et R13
- 6 risques élevés : R2, R4, R5, R7, R9 et R11
- 5 risques moyens : R3, R6, R8, R10 et R12

**Après les mesures**

- Plus aucun risque critique ni élevé
- 9 risques moyens : R1, R2, R3, R5, R6, R7, R9, R11 et R13
- 4 risques faibles : R4, R8, R10 et R12

**Risques résiduels acceptés** : R3, R6, R9 et R11, dont la probabilité est rare. R11 (coupure du moteur en roulant) garde une gravité maximale, il est donc testé en priorité.

<a id="indicateurs"></a>


## Composants et rôles

### Les acteurs

- **Propriétaire** : étudiant qui possède la moto, démarre avec son empreinte, accorde des accès temporaires et reçoit les alertes
- **Invité** : personne à qui le propriétaire prête sa moto pour une durée limitée
- **Administrateur** : responsable désigné par l'association, qui enrôle et révoque les empreintes et gère les motos
- **Agent de sécurité** : surveille les alertes et intervient sur place
- **Voleur** : acteur malveillant pris en compte dans l'analyse
- **Réseau GSM et Service GPS** : systèmes externes qui transportent les messages et fournissent la position

### Composants matériels

Les références sont données à titre d'exemple et seront confirmées en Phase 3.

- **Capteur d'empreintes**
  - Rôle : lire le doigt, extraire un gabarit et le comparer aux modèles stockés dans le capteur
  - Liaison : UART
  - Exemple : capteur capacitif de type R503
- **Microcontrôleur ESP32**
  - Rôle : exécuter le firmware, décider de l'accès et piloter les autres composants
  - Particularité : le Bluetooth LE intégré sert à saisir les codes d'enrôlement et de secours depuis l'application
- **Relais d'allumage**
  - Rôle : autoriser ou interdire le démarrage de la moto
  - Particularité : relais bistable, qui garde son état même sans alimentation (voir R11)
- **Module GSM/GPS**
  - Rôle : envoyer les SMS et les données, fournir la position
  - Liaison : UART
  - Exemple : module 4G ou 2G avec GPS, selon la couverture du réseau
- **Accéléromètre**
  - Rôle : détecter un déplacement de la moto à l'arrêt
  - Liaison : I2C
  - Exemple : capteur de type MPU6050
- **Buzzer et LED**
  - Rôle : informer l'utilisateur (LED verte ou rouge) et dissuader (alarme sonore)
- **Batterie de secours et régulation**
  - Rôle : garder le module actif si la batterie de la moto est débranchée, et adapter la tension de 12 V
- **Boîtier**
  - Rôle : protéger le module de l'eau, de la poussière et des chocs, et détecter son ouverture

<p align="center">
  <img src="docs/assets/Capteur_empreintes.jpeg" width="32%" alt="Capteur d'empreintes">
  <img src="docs/assets/ESP32.jpeg" width="32%" alt="Carte ESP32">
  <img src="docs/assets/Module%204G%20et%20GPS.jpeg" width="32%" alt="Module 4G et GPS">
</p>
<p align="center">
  <img src="docs/assets/Relais%20allumage.jpeg" width="32%" alt="Relais d'allumage">
  <img src="docs/assets/Batterie%20de%20secours.jpeg" width="32%" alt="Batterie de secours">
</p>
<p align="center"><sub>Capteur d'empreintes, carte ESP32, module 4G et GPS, relais d'allumage, batterie de secours</sub></p>

### Composants logiciels du firmware

- **Pilote du capteur** : dialogue avec le capteur d'empreintes
- **Moteur d'authentification** : compare, vérifie l'autorisation et compte les échecs
- **Contrôleur d'allumage** : seul composant qui commande le relais
- **Surveillance des mouvements** : interprète les mesures de l'accéléromètre
- **Gestionnaire d'alertes** : décide des alertes, du buzzer et des messages
- **Module de communication** : transmet les événements et les alertes par GSM
- **Stockage local chiffré** : conserve les autorisations et le journal, même sans réseau

### Composants côté serveur

- **API REST** : point d'entrée unique des modules et de l'application web
- **Base de données** : conserve utilisateurs, motos, autorisations, événements et alertes
- **Service de notifications** : envoie les SMS et les notifications web
- **Application web d'administration** : offre un espace à chaque rôle (administrateur, agent de sécurité, propriétaire)

### Les interfaces

- **ILectureEmpreinte** : fournie par le pilote du capteur
- **IStockage** : fournie par le stockage local chiffré
- **IAuthentification** : fournie par le moteur d'authentification
- **IMouvement** : fournie par la surveillance des mouvements
- **ICommunication** : fournie par le module de communication
- **IApiRest** : fournie par l'API, en HTTPS
- **IPersistance** : fournie par la base de données
- **INotification** : fournie par le service de notifications

Le [diagramme de composants](#composants) montre ces dépendances.

[↑ Retour au sommaire](#sommaire)

---

<a id="schema-de-fonctionnement"></a>

## Schéma de fonctionnement

[![Schéma de fonctionnement de MotoGuard UNSTIM](docs/assets/schema-fonctionnement.png)](docs/assets/schema-fonctionnement.svg)

Lecture du schéma :

1. Le propriétaire pose son doigt sur le capteur
2. Le capteur extrait un gabarit, et le microcontrôleur le compare aux modèles enregistrés
3. Si l'accès est accordé, le microcontrôleur ferme le relais d'allumage
4. La moto peut démarrer, et l'événement est journalisé
5. En cas de refus, la LED rouge s'allume. Après 3 échecs, le démarrage est verrouillé et le buzzer retentit
6. Le module GSM/GPS fournit la position et transmet l'alerte
7. Le propriétaire reçoit un SMS d'alerte
8. Le serveur enregistre l'alerte, puis notifie l'administrateur et l'agent de sécurité par l'application web
9. À l'arrêt, l'accéléromètre signale un mouvement suspect, ce qui conduit aux mêmes alertes

[↑ Retour au sommaire](#sommaire)

---

<a id="scenarios-pratiques"></a>

## Scénarios pratiques

### Scénario 1. Démarrage normal

- **Acteur** : propriétaire
- **Préconditions** : moto équipée, empreinte enrôlée, autorisation active
- **Diagrammes** : [séquence 1](#sequence-1) et [activités](#activites)

1. Le propriétaire arrive à sa moto et pose son doigt sur le capteur
2. Le capteur extrait le gabarit, et le microcontrôleur le compare aux modèles enregistrés
3. Il vérifie que l'autorisation est active et non expirée
4. Le relais se ferme et la LED verte s'allume
5. Le propriétaire démarre la moto
6. L'événement DEMARRAGE_AUTORISE est journalisé, puis envoyé au serveur dès que le réseau est disponible

**Résultat** : la moto démarre en moins de 2 secondes, sans réseau nécessaire.

### Scénario 2. Tentative de vol

<p align="center">
  <img src="docs/assets/Tentative%20de%20vol%20d%C3%A9jou%C3%A9e.jpeg" width="80%" alt="Tentative de vol déjouée">
</p>

- **Acteurs** : voleur, propriétaire, agent de sécurité
- **Préconditions** : moto garée et verrouillée
- **Diagrammes** : [séquence 2](#sequence-2) et [activités](#activites)

1. Un voleur pose un doigt, la LED rouge s'allume et le compteur d'échecs passe à 1
2. Deux autres essais sont refusés
3. Après 3 échecs, le démarrage est verrouillé et le buzzer retentit
4. Le module obtient la position GPS
5. Un SMS part vers le propriétaire, et en parallèle l'alerte est transmise au serveur
6. Le serveur enregistre l'alerte et notifie le propriétaire et l'agent de sécurité
7. L'agent de sécurité prend l'alerte en charge et se rend sur place

**Résultat** : la moto reste immobilisée, et le propriétaire comme la sécurité sont informés en moins de 30 secondes.

### Scénario 3. Enrôlement d'un propriétaire

- **Acteurs** : administrateur, propriétaire
- **Préconditions** : moto équipée du module, propriétaire inscrit dans l'application
- **Diagramme** : [séquence 3](#sequence-3)

1. L'administrateur choisit la moto et le propriétaire dans l'application
2. L'API génère un code d'enrôlement à usage unique
3. L'administrateur saisit le code dans l'application, qui le transmet au module par Bluetooth
4. Le module vérifie le code auprès de l'API et active le mode enrôlement
5. Le propriétaire pose 3 fois le même doigt
6. Le capteur fusionne les captures, crée le modèle et ne renvoie que son numéro d'emplacement
7. L'API crée le modèle d'empreinte et l'autorisation permanente, puis journalise l'événement ENROLEMENT
8. La LED verte confirme l'enrôlement

**Résultat** : le propriétaire peut démarrer sa moto, et aucune image d'empreinte n'a quitté le capteur.

### Scénario 4. Prêt de moto à un invité

- **Acteurs** : propriétaire, invité
- **Préconditions** : le propriétaire a un compte dans l'application

1. Le propriétaire crée un accès temporaire, avec le nom de l'invité et les dates de début et de fin
2. Le serveur génère un code d'enrôlement lié à cet accès
3. L'invité enrôle son doigt, en présence du propriétaire, comme dans le scénario 3
4. L'autorisation, de type TEMPORAIRE, conserve sa date de fin dans le module
5. L'invité démarre la moto comme le propriétaire pendant la période prévue
6. À la date de fin, le module refuse l'invité et supprime son modèle d'empreinte

**Résultat** : l'accès expire tout seul, même sans réseau. Le propriétaire peut aussi le révoquer à tout moment.

### Scénario 5. Doigt blessé et déverrouillage de secours

- **Acteur** : propriétaire
- **Préconditions** : le doigt n'est plus reconnu (blessure, doigt mouillé), le propriétaire a son téléphone

1. Après un ou deux refus, le propriétaire demande le secours dans l'application
2. Le serveur vérifie le compte (mot de passe et second facteur) et fournit un code à usage unique valable 10 minutes
3. Le propriétaire saisit le code dans l'application, qui le transmet au module par Bluetooth
4. Le module vérifie le code localement, grâce à un secret propre à la moto
5. Si le code est valide, le relais se ferme, l'événement SECOURS_UTILISE est journalisé et le propriétaire est notifié
6. Après 3 codes erronés, le démarrage est verrouillé et une alerte est envoyée

**Résultat** : le propriétaire démarre malgré son doigt. Si une alerte est partie par erreur, il l'acquitte dans l'application.

### Scénario 6. Moto déplacée à l'arrêt

- **Acteurs** : voleur, propriétaire, agent de sécurité
- **Préconditions** : moto à l'arrêt, verrouillée, module alimenté

1. L'accéléromètre mesure un mouvement au-dessus du seuil pendant plusieurs secondes
2. Le module déclenche une pré-alarme sonore courte et enregistre l'événement MOUVEMENT_SUSPECT
3. Si le mouvement continue ou si la position GPS change de plus de 50 mètres, le module lève une alerte critique
4. La position est envoyée régulièrement pendant le déplacement, par SMS et vers le serveur
5. L'agent de sécurité suit la position et intervient

**Résultat** : la moto est localisée même si elle n'a jamais démarré. En cas de fausse alerte (vent, choc léger), l'événement reste dans l'historique sans alerte critique. Le seuil, la durée et la distance sont des paramètres à régler lors des essais.

[↑ Retour au sommaire](#sommaire)

---

<a id="limites-et-perspectives"></a>

## Limites et perspectives

**Limites**

- Le démarrage biométrique n'empêche pas qu'une moto soit emportée, d'où l'intérêt d'un antivol mécanique complémentaire (R13)
- Les capteurs d'entrée de gamme détectent mal un faux doigt (R3)
- Le dispositif dépend de la couverture GSM pour les alertes, et d'un abonnement pour la carte SIM
- Un propriétaire contraint par la force peut être obligé de démarrer
- La pluie, la chaleur et les vibrations imposent des essais de robustesse du boîtier

**Perspectives**

- Alerte silencieuse sous la contrainte, avec un doigt dédié
- Tableau de bord statistique des vols évités et des alertes
- Authentification renforcée par un code en plus de l'empreinte
- Déploiement pilote sur quelques motos de l'UNSTIM avant une généralisation

[↑ Retour au sommaire](#sommaire)

---

<a id="diagrammes"></a>

## Les 5 diagrammes

<!-- LUCID : chaque diagramme a un lien contenant REMPLACER. Rechercher ce mot dans ce fichier et coller les vrais liens Lucid. -->

Chaque diagramme est présenté avec son code Mermaid, que GitHub affiche directement, ou avec son image. Les sources PlantUML et les exports PNG et SVG sont dans `diagrams/`, et le dossier `diagrams/lucid/` reçoit les exports Lucid.
Tous nos diagrammes Lucid sont accessibles ici : [Lien Lucid](https://lucid.app/lucidchart/7b467e08-7be7-4c60-9547-f9f50d681b74/edit)


<p align="center">
  <a href="#cas-utilisation"><img src="diagrams/exports/01-cas-utilisation.png" width="48%" alt="Cas d'utilisation"></a>
  <a href="#classes"><img src="diagrams/exports/02-classes.png" width="48%" alt="Classes"></a>
</p>
<p align="center">
  <a href="#composants"><img src="diagrams/exports/03-composants.png" width="48%" alt="Composants"></a>
  <a href="#sequence"><img src="diagrams/exports/04-sequence-echecs-alerte.png" width="48%" alt="Séquence"></a>
</p>
<p align="center">
  <a href="#activites"><img src="diagrams/exports/05-activites.png" width="48%" alt="Activités"></a>
</p>

- [Cas d'utilisation](#cas-utilisation) : qui fait quoi avec le système
- [Classes](#classes) : les données et leurs relations
- [Composants](#composants) : l'architecture logicielle et matérielle
- [Séquence](#sequence) : démarrage normal, échecs et alerte, enrôlement
- [Activités](#activites) : le flux complet avec couloirs

---

<a id="cas-utilisation"></a>

### Diagramme de cas d'utilisation

[![Diagramme de cas d'utilisation](diagrams/exports/01-cas-utilisation.png)](diagrams/exports/01-cas-utilisation.svg)

#### Objectif

Montrer qui interagit avec MotoGuard UNSTIM et ce que le système leur permet de faire, y compris face à un voleur.

#### Lecture du diagramme

**Acteurs**

- Conducteur autorisé, généralisation du Propriétaire et de l'Invité
- Administrateur
- Agent de sécurité
- Voleur, acteur malveillant représenté en rouge
- Réseau GSM et Service GPS, systèmes externes

**Relations include** (le cas inclus est toujours exécuté)

- Démarrer la moto inclut S'authentifier par empreinte
- Tenter de démarrer la moto inclut S'authentifier par empreinte
- Détecter un déplacement suspect inclut Déclencher une alerte
- Déclencher une alerte inclut Envoyer une notification

**Relations extend** (le cas étendu n'intervient que sous condition)

- Déverrouiller en mode secours étend S'authentifier, quand le doigt n'est pas reconnu
- Déclencher une alerte étend S'authentifier, après 3 échecs consécutifs
- Localiser la moto étend Déclencher une alerte, pour joindre la position

#### Choix de conception

- Le voleur est modélisé pour que le système traite explicitement les scénarios malveillants
- La généralisation évite de relier séparément le Propriétaire et l'Invité au démarrage
- Le Réseau GSM et le Service GPS sont des acteurs secondaires, car ils fournissent un service au système

#### Fichiers

- Source PlantUML : [`plantuml/01-cas-utilisation.puml`](diagrams/plantuml/01-cas-utilisation.puml)
- Exports : [PNG](diagrams/exports/01-cas-utilisation.png) · [SVG](diagrams/exports/01-cas-utilisation.svg)
- Version Lucid : [ouvrir sur Lucid](https://lucid.app/lucidchart/7b467e08-7be7-4c60-9547-f9f50d681b74/edit?page=p1#)

---

<a id="classes"></a>

### Diagramme de classes

#### Objectif

Décrire les données et les responsabilités du système : qui possède quelle moto, qui est autorisé à la démarrer, ce que contient le module embarqué et comment les événements deviennent des alertes.

#### Lecture du diagramme

**Utilisateurs**

- Utilisateur est une classe abstraite, spécialisée en Propriétaire, Invité, Administrateur et Agent de sécurité

**Moto et matériel**

- Une Moto est équipée d'un Module biométrique, par composition
- Le Module biométrique est composé d'un Capteur d'empreintes, d'un Relais d'allumage, d'un Accéléromètre et d'un Module GSM/GPS
- Le Module mémorise des Modèles d'empreinte

**Droits d'accès**

- Une Autorisation relie un Utilisateur à une Moto, de façon permanente ou temporaire
- Une Autorisation s'appuie sur un ou plusieurs Modèles d'empreinte
- Le Propriétaire accorde les autorisations, l'Administrateur peut les enrôler et les révoquer

**Supervision**

- Le Module journalise des Événements
- Un Événement peut déclencher une Alerte
- Une Alerte génère des Notifications, composées avec elle, et peut être prise en charge par un Agent de sécurité

**Énumérations** : EtatMoto, TypeAutorisation, StatutAutorisation, TypeEvenement, NiveauAlerte, StatutAlerte, CanalNotification

#### Choix de conception

- Le Modèle d'empreinte ne contient qu'un numéro d'emplacement dans le capteur, jamais l'image brute de l'empreinte
- Le seuil d'échecs est un attribut du Module (3 par défaut), donc paramétrable
- Les identifiants sont des UUID, ce qui évite les identifiants devinables

#### Version Mermaid

```mermaid
classDiagram
direction TB

class Utilisateur {
  <<abstract>>
  -UUID idUtilisateur
  -String nom
  -String prenom
  -String telephone
  -String email
  -StatutCompte statut
  +seConnecter() boolean
  +consulterHistorique() List~Evenement~
}
class Proprietaire {
  -String matriculeEtudiant
  +accorderAccesTemporaire(invite, duree) Autorisation
  +demanderSecours(moto) String
}
class Invite {
  -String motif
}
class Administrateur {
  -String niveauAcces
  +enroler(utilisateur, moto) Autorisation
  +revoquerAutorisation(autorisation) void
  +gererMotos() void
}
class AgentSecurite {
  -String matriculeAgent
  +superviserAlertes() List~Alerte~
  +localiserMoto(moto) Coordonnees
}
class Moto {
  -UUID idMoto
  -String immatriculation
  -String marque
  -String modele
  -EtatMoto etat
  +verrouiller() void
  +deverrouiller() void
}
class ModuleBiometrique {
  -UUID idModule
  -String versionFirmware
  -int niveauBatterie
  -int seuilEchecs = 3
  -DateTime dernierContact
  +authentifier() ResultatAuth
  +enregistrerEmpreinte() ModeleEmpreinte
  +journaliser(type) Evenement
  +verrouiller() void
}
class CapteurEmpreintes {
  -String reference
  -int capaciteModeles
  +capturer() Gabarit
  +comparer(gabarit) int
}
class RelaisAllumage {
  -EtatRelais etat
  +fermer() void
  +ouvrir() void
}
class Accelerometre {
  -float seuilMouvement
  +detecterMouvement() boolean
}
class ModuleGsmGps {
  -String numeroSim
  +envoyerSms(numero, message) boolean
  +obtenirPosition() Coordonnees
}
class ModeleEmpreinte {
  -UUID idModele
  -int emplacement
  -String doigt
  -DateTime dateEnrolement
}
class Autorisation {
  -UUID idAutorisation
  -TypeAutorisation type
  -DateTime dateDebut
  -DateTime dateFin
  -StatutAutorisation statut
  +estValide() boolean
  +revoquer() void
}
class Evenement {
  -UUID idEvenement
  -DateTime horodatage
  -TypeEvenement type
  -String detail
}
class Alerte {
  -UUID idAlerte
  -NiveauAlerte niveau
  -float latitude
  -float longitude
  -StatutAlerte statut
  +notifier() void
  +acquitter() void
}
class Notification {
  -UUID idNotification
  -CanalNotification canal
  -String message
  -DateTime dateEnvoi
  +envoyer() boolean
}

class EtatMoto {
  <<enumeration>>
  VERROUILLEE
  DEVERROUILLEE
  EN_ALARME
}
class TypeAutorisation {
  <<enumeration>>
  PERMANENTE
  TEMPORAIRE
}
class StatutAutorisation {
  <<enumeration>>
  ACTIVE
  EXPIREE
  REVOQUEE
}
class TypeEvenement {
  <<enumeration>>
  DEMARRAGE_AUTORISE
  ECHEC_AUTHENTIFICATION
  VERROUILLAGE
  SECOURS_UTILISE
  MOUVEMENT_SUSPECT
  ENROLEMENT
  REVOCATION
}
class NiveauAlerte {
  <<enumeration>>
  MOYEN
  CRITIQUE
}
class StatutAlerte {
  <<enumeration>>
  OUVERTE
  ACQUITTEE
  CLOTUREE
}
class CanalNotification {
  <<enumeration>>
  SMS
  WEB
}

Utilisateur <|-- Proprietaire
Utilisateur <|-- Invite
Utilisateur <|-- Administrateur
Utilisateur <|-- AgentSecurite

Proprietaire "1" -- "1..*" Moto : possède
Moto "1" *-- "1" ModuleBiometrique : équipée de
ModuleBiometrique "1" *-- "1" CapteurEmpreintes
ModuleBiometrique "1" *-- "1" RelaisAllumage
ModuleBiometrique "1" *-- "1" Accelerometre
ModuleBiometrique "1" *-- "1" ModuleGsmGps
ModuleBiometrique "1" -- "0..*" ModeleEmpreinte : mémorise

Utilisateur "1" -- "0..*" Autorisation : bénéficie de
Proprietaire "1" -- "0..*" Autorisation : accorde
Autorisation "0..*" -- "1" Moto : donne accès à
Autorisation "1" -- "1..*" ModeleEmpreinte : s'appuie sur

ModuleBiometrique "1" -- "0..*" Evenement : journalise
Evenement "0..*" -- "0..1" Utilisateur : concerne
Evenement "1" -- "0..1" Alerte : déclenche
Alerte "1" *-- "1..*" Notification : génère
Notification "0..*" -- "1" Utilisateur : destinataire
Alerte "0..*" -- "0..1" AgentSecurite : prise en charge par
```

<details>
<summary>Voir l'image PlantUML</summary>

[![Diagramme de classes](diagrams/exports/02-classes.png)](diagrams/exports/02-classes.svg)

</details>

#### Fichiers

- Source PlantUML : [`plantuml/02-classes.puml`](diagrams/plantuml/02-classes.puml)
- Source Mermaid : [`mermaid/02-classes.mmd`](diagrams/mermaid/02-classes.mmd)
- Exports : [PNG](diagrams/exports/02-classes.png) · [SVG](diagrams/exports/02-classes.svg)
- Version Lucid : [ouvrir sur Lucid](https://lucid.app/lucidchart/7b467e08-7be7-4c60-9547-f9f50d681b74/edit?page=p2#)

---

<a id="composants"></a>

### Diagramme de composants

[![Diagramme de composants](diagrams/exports/03-composants.png)](diagrams/exports/03-composants.svg)

#### Objectif

Montrer comment le logiciel et le matériel s'organisent, et par quelles interfaces les composants communiquent.

#### Lecture du diagramme

**Dispositif embarqué sur la moto**

- Firmware sur ESP32, avec 7 composants : Module de communication, Gestionnaire d'alertes, Moteur d'authentification, Surveillance des mouvements, Contrôleur d'allumage, Pilote du capteur, Stockage local chiffré
- Matériel : Module GSM/GPS, Buzzer et LED, Accéléromètre, Relais d'allumage, Capteur d'empreintes
- Liaisons firmware vers matériel : UART, GPIO et I2C

**Serveur MotoGuard**

- API REST
- Service de notifications
- Base de données

**Poste d'administration**

- Application web d'administration

**Interfaces** (le nom figure sur chaque flèche pointillée)

- ILectureEmpreinte, IStockage, IAuthentification, IMouvement, ICommunication à l'intérieur du firmware
- IApiRest (HTTPS), utilisée par le firmware et par l'application web
- IPersistance et INotification à l'intérieur du serveur
- Le Service de notifications envoie les SMS par le Réseau GSM

#### Choix de conception

- Le Moteur d'authentification ne dépend que du Pilote du capteur et du Stockage, ce qui le rend testable sans matériel
- Le Contrôleur d'allumage est le seul composant qui commande le relais
- Le firmware décide seul de l'accès : la moto démarre même sans réseau

#### Fichiers

- Source PlantUML : [`plantuml/03-composants.puml`](diagrams/plantuml/03-composants.puml)
- Exports : [PNG](diagrams/exports/03-composants.png) · [SVG](diagrams/exports/03-composants.svg)
- Version Lucid : [ouvrir sur Lucid](https://lucid.app/lucidchart/7b467e08-7be7-4c60-9547-f9f50d681b74/edit?page=p3#)

---

<a id="sequence"></a>

### Diagramme de séquence

Trois séquences couvrent les situations principales du système.

- Séquence 1, le démarrage normal
- Séquence 2, les échecs répétés et l'alerte
- Séquence 3, l'enrôlement

<a id="sequence-1"></a>

#### Séquence 1. Démarrage normal

Le propriétaire pose son doigt, le capteur extrait un gabarit et le microcontrôleur le compare aux modèles enregistrés. Si l'autorisation est valide, le relais se ferme, la LED verte s'allume et l'événement est journalisé puis envoyé à l'API. Sans réseau, l'événement est conservé et transmis plus tard.

```mermaid
sequenceDiagram
    autonumber
    actor P as Propriétaire
    box rgb(234,242,251) Dispositif embarqué
        participant S as Capteur d'empreintes
        participant M as Microcontrôleur ESP32
        participant R as Relais d'allumage
        participant L as Buzzer et LED
        participant G as Module GSM/GPS
    end
    participant A as API MotoGuard

    P->>S: Pose le doigt
    S->>S: Capture l'empreinte et extrait le gabarit
    S->>M: Gabarit capturé
    M->>M: Compare aux modèles enregistrés
    M->>M: Vérifie l'autorisation (active et non expirée)
    alt Accès accordé
        M->>R: fermer()
        R-->>M: Allumage autorisé
        M->>L: LED verte
        M-->>P: Moto prête à démarrer
        P->>P: Démarre le moteur
        M->>M: Journalise l'événement DEMARRAGE_AUTORISE
        M->>G: Transmettre l'événement
        G->>A: POST /evenements (HTTPS)
        A-->>G: 201 Créé
    end
    Note over M,A: Si le réseau est indisponible, l'événement reste en mémoire et sera envoyé à la prochaine connexion.
```

<details>
<summary>Voir l'image PlantUML</summary>

[![Démarrage normal](diagrams/exports/04-sequence-demarrage.png)](diagrams/exports/04-sequence-demarrage.svg)

</details>

- Source PlantUML : [`plantuml/04-sequence-demarrage.puml`](diagrams/plantuml/04-sequence-demarrage.puml)
- Source Mermaid : [`mermaid/04-sequence-demarrage.mmd`](diagrams/mermaid/04-sequence-demarrage.mmd)
- Exports : [PNG](diagrams/exports/04-sequence-demarrage.png) · [SVG](diagrams/exports/04-sequence-demarrage.svg)
- Version Lucid : [ouvrir sur Lucid](https://lucid.app/lucidchart/7b467e08-7be7-4c60-9547-f9f50d681b74/edit?page=p5#)

<a id="sequence-2"></a>

#### Séquence 2. Échecs répétés et alerte

Après 3 tentatives refusées, le microcontrôleur verrouille le démarrage, déclenche le buzzer et récupère la position GPS. Deux actions partent en parallèle : un SMS direct au propriétaire, et une alerte transmise à l'API, qui notifie le propriétaire et l'agent de sécurité. L'agent peut ensuite prendre l'alerte en charge.

```mermaid
sequenceDiagram
    autonumber
    actor V as Voleur
    box rgb(234,242,251) Dispositif embarqué
        participant S as Capteur d'empreintes
        participant M as Microcontrôleur ESP32
        participant R as Relais d'allumage
        participant L as Buzzer et LED
        participant G as Module GSM/GPS
    end
    participant A as API MotoGuard
    participant N as Service de notifications
    actor P as Propriétaire
    actor AG as Agent de sécurité

    M->>M: échecs = 0
    loop Jusqu'à 3 tentatives refusées
        V->>S: Pose un doigt
        S->>M: Gabarit capturé
        M->>M: Comparaison, aucun modèle reconnu
        M->>L: LED rouge
        M->>M: échecs = échecs + 1
    end
    M->>R: ouvrir() et verrouiller le démarrage
    M->>L: Déclenche le buzzer
    M->>G: obtenirPosition()
    G-->>M: Coordonnées GPS
    par Alerte vers le propriétaire
        M->>G: envoyerSms(propriétaire, position)
        G->>P: SMS d'alerte
    and Alerte vers le serveur
        M->>G: Transmettre l'alerte
        G->>A: POST /alertes (HTTPS)
        A->>A: Enregistre l'alerte et l'événement
        A->>N: Demande de notification
        N->>AG: Notification web
        N->>P: Notification web
        A-->>G: 201 Créé
    end
    AG->>A: Prend en charge l'alerte
    A-->>AG: Alerte acquittée
    Note over M: Le démarrage reste verrouillé tant que le propriétaire n'a pas utilisé son empreinte ou le mode secours.
```

<details>
<summary>Voir l'image PlantUML</summary>

[![Échecs répétés et alerte](diagrams/exports/04-sequence-echecs-alerte.png)](diagrams/exports/04-sequence-echecs-alerte.svg)

</details>

- Source PlantUML : [`plantuml/04-sequence-echecs-alerte.puml`](diagrams/plantuml/04-sequence-echecs-alerte.puml)
- Source Mermaid : [`mermaid/04-sequence-echecs-alerte.mmd`](diagrams/mermaid/04-sequence-echecs-alerte.mmd)
- Exports : [PNG](diagrams/exports/04-sequence-echecs-alerte.png) · [SVG](diagrams/exports/04-sequence-echecs-alerte.svg)
- Version Lucid : [ouvrir sur Lucid](https://lucid.app/lucidchart/7b467e08-7be7-4c60-9547-f9f50d681b74/edit?page=p6#)

<a id="sequence-3"></a>

#### Séquence 3. Enrôlement

L'administrateur lance l'enrôlement depuis l'application web et obtient un code à usage unique. Il le saisit dans l'application, qui le transmet au dispositif par Bluetooth, puis le propriétaire pose 3 fois le même doigt, et le capteur crée le modèle. Le serveur ne reçoit que le numéro d'emplacement, puis crée l'autorisation permanente.

```mermaid
sequenceDiagram
    autonumber
    actor AD as Administrateur
    participant W as Application web d'administration
    participant A as API MotoGuard
    participant DB as Base de données
    box rgb(234,242,251) Dispositif embarqué
        participant M as Microcontrôleur ESP32
        participant S as Capteur d'empreintes
    end
    actor P as Propriétaire

    AD->>W: Choisit la moto et le propriétaire
    W->>A: POST /enrolements (moto, utilisateur)
    A->>DB: Vérifie l'identité et la moto
    DB-->>A: Données valides
    A->>A: Génère un code d'enrôlement à usage unique
    A-->>W: Code d'enrôlement
    W-->>AD: Affiche le code

    AD->>M: Saisit le code dans l'application (liaison Bluetooth)
    M->>A: Vérifie le code (HTTPS)
    A-->>M: Code valide
    M->>S: Active le mode enrôlement
    loop 3 captures du même doigt
        M-->>P: Demande de poser le doigt
        P->>S: Pose le doigt
        S->>S: Capture l'empreinte
    end
    S->>S: Fusionne les captures et crée le modèle
    S-->>M: Emplacement du modèle (numéro)
    M->>A: POST /modeles (emplacement, doigt)
    A->>DB: Crée ModeleEmpreinte et Autorisation PERMANENTE
    A->>DB: Journalise l'événement ENROLEMENT
    A-->>M: 201 Créé
    M-->>P: LED verte, enrôlement réussi
    A-->>W: Enrôlement confirmé
    W-->>AD: Confirmation affichée
    Note over S,M: Le modèle d'empreinte reste dans le capteur. Le serveur ne reçoit que le numéro d'emplacement.
```

<details>
<summary>Voir l'image PlantUML</summary>

[![Enrôlement](diagrams/exports/04-sequence-enrolement.png)](diagrams/exports/04-sequence-enrolement.svg)

</details>

- Source PlantUML : [`plantuml/04-sequence-enrolement.puml`](diagrams/plantuml/04-sequence-enrolement.puml)
- Source Mermaid : [`mermaid/04-sequence-enrolement.mmd`](diagrams/mermaid/04-sequence-enrolement.mmd)
- Exports : [PNG](diagrams/exports/04-sequence-enrolement.png) · [SVG](diagrams/exports/04-sequence-enrolement.svg)
- Version Lucid : [ouvrir sur Lucid](https://lucid.app/lucidchart/7b467e08-7be7-4c60-9547-f9f50d681b74/edit?page=p7#)

#### Choix de conception

- Les décisions d'accès se prennent sur le dispositif, sans dépendre du réseau
- Les deux actions de l'alerte sont parallèles, pour que le SMS parte même si le serveur est injoignable
- L'enrôlement exige la présence physique de l'administrateur et un code à usage unique

---

<a id="activites"></a>

### Diagramme d'activités

#### Objectif

Décrire le flux complet de l'authentification biométrique, du doigt posé jusqu'au démarrage ou à l'alerte, en indiquant qui fait quoi.

#### Lecture du diagramme

**Couloirs**

- Utilisateur
- Module embarqué
- Serveur
- Agent de sécurité

**Étapes principales**

- Le module remet le compteur d'échecs à zéro puis boucle : capture, comparaison, vérification de l'autorisation
- Un refus allume la LED rouge et incrémente le compteur
- La boucle s'arrête dès que l'accès est accordé ou que 3 échecs sont atteints

**Si l'accès est accordé** (traitements parallèles)

- Le relais se ferme et la LED verte s'allume
- L'utilisateur démarre le moteur
- Le module journalise l'événement et le serveur l'enregistre

**Après 3 échecs** (3 branches parallèles)

- Buzzer et LED
- Position GPS puis SMS au propriétaire
- Alerte transmise au serveur, notification, puis prise en charge par l'agent de sécurité

#### Version Mermaid

```mermaid
flowchart TD
    subgraph U["Utilisateur"]
        U1(["Début"]) --> U2["Approche de la moto"]
        U3["Pose le doigt sur le capteur"]
        U4["Démarrer le moteur"]
    end

    subgraph M["Module embarqué"]
        M0["échecs = 0"]
        M1["Capturer l'empreinte"]
        M2["Comparer aux modèles enregistrés"]
        M3["Vérifier l'autorisation"]
        D1{"Accès accordé ?"}
        M4["Allumer la LED rouge"]
        M5["échecs = échecs + 1"]
        D2{"Accès refusé et échecs inférieur à 3 ?"}
        D3{"Accès accordé ?"}
        M6["Fermer le relais d'allumage"]
        M7["Allumer la LED verte"]
        M8["Journaliser DEMARRAGE_AUTORISE"]
        M9["Verrouiller le démarrage"]
        M10["Déclencher le buzzer et la LED"]
        M11["Obtenir la position GPS"]
        M12["Envoyer le SMS au propriétaire"]
        M13["Transmettre l'alerte au serveur"]
    end

    subgraph S["Serveur"]
        S1["Enregistrer l'événement"]
        S2["Enregistrer l'alerte"]
        S3["Notifier l'administrateur et l'agent de sécurité"]
    end

    subgraph AG["Agent de sécurité"]
        A1["Prendre en charge l'alerte"]
        A2(["Fin"])
    end

    U2 --> M0 --> U3 --> M1 --> M2 --> M3 --> D1
    D1 -- non --> M4 --> M5 --> D2
    D1 -- oui --> D2
    D2 -- oui --> U3
    D2 -- non --> D3
    D3 -- oui --> M6 --> M7
    M7 --> U4
    M7 --> M8 --> S1
    D3 -- non, 3 échecs --> M9
    M9 --> M10
    M9 --> M11 --> M12
    M9 --> M13 --> S2 --> S3 --> A1 --> A2
```

<details>
<summary>Voir l'image PlantUML</summary>

[![Diagramme d'activités](diagrams/exports/05-activites.png)](diagrams/exports/05-activites.svg)

</details>

#### Fichiers

- Source PlantUML : [`plantuml/05-activites.puml`](diagrams/plantuml/05-activites.puml)
- Source Mermaid : [`mermaid/05-activites.mmd`](diagrams/mermaid/05-activites.mmd)
- Exports : [PNG](diagrams/exports/05-activites.png) · [SVG](diagrams/exports/05-activites.svg)
- Version Lucid : [ouvrir sur Lucid](https://lucid.app/lucidchart/7b467e08-7be7-4c60-9547-f9f50d681b74/edit?page=p4#)

**Régénérer les exports**

```bash
cd diagrams
java -jar plantuml.jar -charset UTF-8 -tpng -o exports plantuml/*.puml
java -jar plantuml.jar -charset UTF-8 -tsvg -o exports plantuml/*.puml
```

[↑ Retour au sommaire](#sommaire)

---

<a id="modele-3d"></a>

## Modèle 3D des boîtiers

[![Vue éclatée des boîtiers](3d/previews/exploded.png)](3d/previews/exploded.png)

### Pièces modélisées

Le dispositif tient dans trois ensembles, qui correspondent à l'architecture du système.

- **Boîtier principal**, caché sous la selle ou le carénage
  - Base et couvercle
  - Contient l'ESP32, le module 4G et GNSS, le relais, le convertisseur, l'accéléromètre, le buzzer et la batterie de secours
- **Lecteur d'empreinte**, placé à portée de main
  - Base et couvercle percé pour le capteur R503
  - Relié au boîtier principal par un câble
- **Support de guidon**
  - Partie haute, qui reçoit le lecteur
  - Partie basse, qui serre le guidon de 22 mm avec 2 vis M4

### Dimensions

- Boîtier principal : 128.8 × 104.8 × 33.4 mm, sans les oreilles de fixation ni les pattes
- Lecteur : 42.8 × 34.8 × 25.4 mm
- Support de guidon : 15 mm pour la partie haute et 14 mm pour la partie basse

### Contenu du boîtier principal

[![Disposition des composants](3d/previews/main-open.png)](3d/previews/main-open.png)

Les blocs de couleur représentent les composants.

- Vert : ESP32
- Jaune : module 4G et GNSS
- Violet : convertisseur 12 V vers 5 V
- Orange : accéléromètre
- Gris : buzzer
- Bleu clair : support et cellule 18650
- Rouge : relais d'allumage

Des clips d'angle maintiennent chaque composant. Trois passe-câbles M12 sont percés sur le côté gauche, pour l'alimentation, la sortie du relais et le câble du lecteur.

### Fichiers

- Source paramétrique : [`motoguard_enclosure.scad`](3d/motoguard_enclosure.scad)
- Fichiers STL
  - [`stl/main-base.stl`](3d/stl/main-base.stl)
  - [`stl/main-lid.stl`](3d/stl/main-lid.stl)
  - [`stl/reader-base.stl`](3d/stl/reader-base.stl)
  - [`stl/reader-lid.stl`](3d/stl/reader-lid.stl)
  - [`stl/clamp-upper.stl`](3d/stl/clamp-upper.stl)
  - [`stl/clamp-lower.stl`](3d/stl/clamp-lower.stl)
- Aperçus : [assemblage](3d/previews/assembly.png), [vue éclatée](3d/previews/exploded.png), [boîtier ouvert](3d/previews/main-open.png), [plateau d'impression](3d/previews/print-plate.png)

GitHub affiche les fichiers STL en 3D interactive : il suffit de les ouvrir dans le dépôt.

### Impression

[![Plateau d'impression](3d/previews/print-plate.png)](3d/previews/print-plate.png)

- Matériau : PETG ou ASA, car le PLA se déforme sous la chaleur
- Hauteur de couche 0,2 mm, 3 périmètres, remplissage 25 %
- Bases imprimées debout, couvercles à plat
- Partie haute du support imprimée à l'envers, rainure vers le haut, comme sur le plateau

### Visserie

- 4 vis M3 × 10 pour le couvercle du boîtier principal, taraudées dans les oreilles
- 4 vis M3 × 10 pour le couvercle du lecteur
- 2 vis M3 × 12 pour fixer le lecteur sur le support de guidon
- 2 vis M4 avec écrous pour serrer le support sur le guidon
- 1 cordon d'étanchéité de 2 mm de diamètre, posé dans la rainure de chaque couvercle

### Assemblage

1. Poser les composants dans les clips du boîtier principal et passer les câbles dans les passe-câbles
2. Placer le cordon d'étanchéité dans la rainure du couvercle, puis visser le couvercle
3. Monter le capteur R503 dans le couvercle du lecteur avec son écrou, puis le relier à l'ESP32 par le câble
4. Visser le couvercle du lecteur sur sa base
5. Fixer le lecteur sur la partie haute du support, puis serrer le support sur le guidon

### À vérifier avant impression

- Les dimensions des composants réels, à reporter en tête du fichier `.scad` si elles diffèrent
- Le diamètre du trou du capteur R503, fixé à 24,4 mm
- Le diamètre du guidon, fixé à 22,4 mm avec la tolérance
- Un essai à échelle réduite d'une pièce, avant d'imprimer le jeu complet

L'étanchéité repose sur le cordon et les passe-câbles. Elle protège des éclaboussures, sans indice de protection certifié.

### Régénérer les fichiers

```bash
cd 3d
openscad -D 'part="main_base"' -o stl/main-base.stl motoguard_enclosure.scad
openscad -D 'part="exploded"' -o previews/exploded.png --camera=0,0,0,62,0,28,0 --viewall --autocenter motoguard_enclosure.scad
```

Les noms de pièces acceptés sont main_base, main_lid, reader_base, reader_lid, clamp_upper, clamp_lower, assembly, exploded, main_open et print_plate.

### Rendus réalistes

<p align="center">
  <img src="docs/assets/Bo%C3%AEtier%20principal%20ferm%C3%A9.jpeg" width="48%" alt="Boîtier principal fermé">
  <img src="docs/assets/Bo%C3%AEtier%20principal%20ouvert.jpeg" width="48%" alt="Boîtier principal ouvert">
</p>
<p align="center">
  <img src="docs/assets/Lecteur%20empreinte.jpeg" width="48%" alt="Lecteur d'empreinte">
  <img src="docs/assets/Vue%20%C3%A9clat%C3%A9e.jpeg" width="48%" alt="Vue éclatée des composants">
</p>
<p align="center"><sub>Boîtier principal fermé et ouvert, lecteur d'empreinte, vue éclatée des composants</sub></p>

[↑ Retour au sommaire](#sommaire)

---

<a id="materiel-et-cout"></a>

## Matériel et coût

Les montants sont des **coûts estimés** pour un prototype, en FCFA, calculés avec 1 USD ≈ 585 FCFA. Ils servent à dimensionner le projet et se remplacent par les prix des fournisseurs choisis.

### Liste de matériel

#### Électronique embarquée

- Capteur d'empreintes capacitif de type R503, quantité 1, de 15 200 à 23 400 FCFA
- Microcontrôleur ESP32 (carte de développement), quantité 1, de 2 900 à 5 800 FCFA
- Module 4G et GNSS de type A7670E, avec antennes, quantité 1, de 11 700 à 19 300 FCFA
- Accéléromètre de type MPU6050, quantité 1, de 1 200 à 2 300 FCFA
- Buzzer, quantité 1, de 600 à 1 200 FCFA

#### Alimentation et protection

- Relais bistable 12 V, 30 A, à deux contacts (allumage et démarreur), quantité 1, de 4 700 à 8 800 FCFA
- Convertisseur 12 V vers 5 V, quantité 1, de 1 200 à 2 300 FCFA
- Support 18650, cellule et module de charge avec protection, quantité 1, de 3 500 à 5 800 FCFA
- Fusible et porte-fusible, quantité 1, de 600 à 1 200 FCFA

#### Câblage et visserie

- Câbles, cosses et gaine thermorétractable, quantité 1 lot, de 2 900 à 5 800 FCFA
- Passe-câbles M12, quantité 3, de 1 800 à 2 900 FCFA
- Visserie M3 et M4, écrous et cordon d'étanchéité, quantité 1 lot, de 1 800 à 2 900 FCFA

#### Boîtiers

- Impression 3D en PETG des 6 pièces, quantité 1 lot, de 2 900 à 7 000 FCFA

#### Connectivité

- Carte SIM, quantité 1, de 500 à 1 000 FCFA
- Forfait mensuel SMS et données, de 1 000 à 2 000 FCFA par mois

### Coût total

**Un prototype**

- Composants et boîtiers : de 51 000 à 88 700 FCFA
- Frais d'import et de transport (15 %) : de 7 600 à 13 300 FCFA
- Carte SIM : de 500 à 1 000 FCFA
- **Total : de 59 100 à 103 000 FCFA**
- Coût récurrent : de 12 000 à 24 000 FCFA par an pour le forfait

**Une série de 10 motos** (remise de volume de 15 % sur le matériel)

- **Total : de 503 100 à 877 000 FCFA**
- Soit de 50 300 à 87 700 FCFA par moto

**Repère** : une moto neuve de 100 à 125 cm³ coûte de l'ordre de 400 000 à 600 000 FCFA. Le dispositif représente donc environ 10 à 26 % du prix d'une moto, pour éviter une perte qui peut atteindre la totalité de cette somme.

### Variante à carte intégrée

Une carte unique qui réunit l'ESP32, le module 4G et le GNSS (de type LILYGO T-A7670E) remplace deux éléments.

- ESP32 et module 4G séparés : de 14 600 à 25 100 FCFA
- Carte intégrée : de 16 400 à 21 100 FCFA
- Avantages : moins de câblage et un boîtier principal plus petit
- Point à vérifier : certaines variantes de ces cartes ne gèrent pas les SMS, il faut confirmer ce point avant l'achat

### Points d'attention

- **Chaleur** : le capteur R503 fonctionne de −20 à +60 °C. Au soleil, sur un guidon, cette limite peut être dépassée. Le boîtier du lecteur est à choisir de couleur claire, à placer à l'ombre autant que possible, et à tester par forte chaleur.
- **Matériau des boîtiers** : le PETG ou l'ASA, pas le PLA, qui se déforme à la chaleur.
- **Réseau mobile** : le module A7670E bascule sur la 2G si la 4G manque. Vérifier que ses bandes de fréquences correspondent à celles des opérateurs locaux.
- **Relais bistable** : il garde son état sans alimentation, ce qui empêche l'arrêt du moteur en cas de panne du module (risque R11). Si aucun relais à deux contacts n'est disponible, il faut deux relais simples et un boîtier principal un peu plus grand.
- **Alimentation** : le module se branche en permanence sur la batterie de la moto, derrière un fusible, pour surveiller la moto à l'arrêt. La batterie de secours prend le relais si ce branchement est coupé, et permet d'envoyer l'alerte (risque R2).

[↑ Retour au sommaire](#sommaire)

---

<a id="prototype"></a>

## Prototype et tests

### Contenu

- [`core/motoguard_core.h`](prototype/core/motoguard_core.h) : la logique du système, sans dépendance au matériel
- [`tests/test_core.cpp`](prototype/tests/test_core.cpp) : 10 groupes de tests qui rejouent les scénarios de l'analyse

La logique ne dépend d'aucune carte : elle se compile et se teste sur un ordinateur. Le firmware et la simulation l'utiliseront ensuite tels quels.

### Lancer les tests

```bash
cd prototype/tests
g++ -std=c++17 -I../core test_core.cpp -o test_core
./test_core
```

### Ce que les tests vérifient

- Scénario 1 : un doigt valide ferme le relais et allume la LED verte
- Scénario 2 : 3 échecs déclenchent le verrouillage, le buzzer et un seul SMS avec la position, et le propriétaire débloque tout
- Scénario 4 : l'accès d'un invité expire à la date prévue
- Scénario 5 : le code de secours débloque, et 3 codes faux déclenchent l'alerte
- Scénario 6 : un mouvement continu à l'arrêt déclenche la pré-alarme puis l'alerte, une secousse brève ne fait rien
- Risque R11 : le relais n'est jamais ouvert pendant que le moteur tourne
- Réarmement : l'allumage est coupé de nouveau 60 secondes après l'arrêt du moteur
- Risque R2 : la perte de l'alimentation principale envoie une alerte

### À venir

- Schéma de câblage et tableau des connexions
- Simulation Wokwi, avec des boutons à la place du capteur d'empreintes

[↑ Retour au sommaire](#sommaire)

---

<a id="bonus"></a>

## Bonus

### Énoncé

Une chambre d'hôtel avec petit déjeuner coûte 160 €. Le petit déjeuner coûte
120 € de moins que la chambre. Quel est le prix de chaque produit ?

### Résolution

Soit c le prix de la chambre seule et p celui du petit déjeuner.

- Prix total : c + p = 160
- Écart : p = c − 120

On remplace p dans la première équation : c + (c − 120) = 160, donc 2c = 280
et c = 140.

On en déduit p = 140 − 120 = 20.

### Résultat

- Chambre : **140 €**
- Petit déjeuner : **20 €**

Vérification : 140 + 20 = 160 et 140 − 20 = 120.

[↑ Retour au sommaire](#sommaire)

---

<a id="structure-du-depot"></a>

## Structure du dépôt

```text
.
├── README.md        tout le travail, du contexte au prototype
├── LICENSE
├── docs/assets/     figures (schéma, matrice des risques) et images à ajouter
├── diagrams/
│   ├── plantuml/    sources PlantUML des 5 diagrammes
│   ├── mermaid/     versions Mermaid
│   ├── exports/     images PNG et SVG
│   └── lucid/       exports Lucid
├── 3d/
│   ├── motoguard_enclosure.scad   source OpenSCAD paramétrique
│   ├── stl/                       fichiers prêts pour l'impression
│   └── previews/                  aperçus
└── prototype/
    ├── core/        logique du système, sans matériel
    └── tests/       tests de la logique
```

[↑ Retour au sommaire](#sommaire)

---

<a id="contexte-et-auteur"></a>

## Contexte et auteur

Travail réalisé à l'UNSTIM par **Parfait Botchi**, élève ingénieur à l'ENSGMM.

[↑ Retour au sommaire](#sommaire)
