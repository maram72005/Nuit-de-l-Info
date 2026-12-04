# 🌕 LUNARSAFE — Survie intelligente en base lunaire sur STM32

## 1. Overview

Inspiré du thème de la **Nuit de l'Info 2018** (*« la survie en situation extrême »*), **LunarSafe** est un système conçu pour maintenir une base lunaire en vie — une étape clé avant d'aller plus loin dans l'espace, notamment vers Mars, dans la continuité des grands programmes lunaires internationaux et des réseaux de satellites en orbite autour de la Lune.

Sur la Lune, tout est extrême et peut basculer très vite : un **cycle jour/nuit de 14 jours terrestres** impose une gestion stricte de l'énergie et de la lumière (avec des panneaux solaires placés sur les zones les plus éclairées), tandis que l'environnement extérieur hostile (poussière lunaire, températures, sécurité des sorties extérieures pour la recherche) et les communications vers la Terre exigent une vigilance constante. À l'intérieur de la base, il faut préserver un environnement vivable (**température, pression, luminosité**) avec la consommation la plus faible possible.

Une simple lecture des données sur l'interface ne suffit plus face à des changements brusques. Avec **LunarSafe**, nous embarquons une **IA légère directement sur un microcontrôleur STM32** pour surveiller les paramètres en temps réel, anticiper les situations critiques, envoyer des alertes vers la Terre et optimiser les décisions avec un minimum d'énergie. 

![Capture d'écran](Capture%20d'%C3%A9cran%202026-12-03%20210042.png)


## Communication et choix de la technologie LoRa

Sur la Lune, les communications sont vitales : il faut relier les capteurs ou les équipes en sortie extérieure à la base, puis faire remonter les données et alertes vers la station / le relais orbital sans infrastructure lourde.

### Pourquoi LoRa plutôt que le Wi-Fi ou le Bluetooth ?

* **Portée bien supérieure** : le Wi-Fi et le Bluetooth ont une portée limitée et nécessitent une infrastructure dense ou une proximité immédiate. **LoRa** (*Long Range*) est conçu pour transmettre des messages sur de longues distances à faible débit, ce qui convient mieux à un terrain dégagé et étendu comme la surface lunaire.
* **Faible consommation énergétique** : comme la base doit économiser chaque watt (surtout lors des nuits lunaires de 14 jours), LoRa permet des émissions ponctuelles et économes en énergie, contrairement à des liaisons gourmandes ou constantes.
* **Déploiement léger avec une gateway** : plutôt que de multiplier des émetteurs lourds type Wi-Fi sur un nouvel environnement, une **gateway LoRa** centralise les messages reçus des nœuds/capteurs et les transmet vers le système de supervision ou la liaison montante vers la Terre.

### Comment fonctionne la transmission LoRa (en bref) ?

LoRa utilise la modulation **CSS** (*Chirp Spread Spectrum*) : le signal varie progressivement en fréquence (comme un « chirp ») dans une bande radio donnée. Ce principe rend la liaison plus résistante au bruit et aux interférences, et permet de recevoir des signaux très faibles à grande distance, au prix d'un débit volontairement modéré — idéal pour des mesures capteurs, des états système et des alertes critiques.

### Adaptation au milieu lunaire

Sur la Lune, l'absence d'atmosphère terrestre supprime l'atténuation liée à la météo ou à la vapeur d'eau, mais le relief (cratères, collines) et la ligne de visée jouent un rôle clé : placer une **gateway** en point haut ou sur une zone dégagée améliore la couverture des capteurs et des sorties extérieures, tout en gardant un matériel léger et sobre pour le système embarqué.

![Lora](lora.png.jpg) 



 ## Capteurs, mesures, énergie et lien avec l'IA

Pour surveiller la base lunaire et tout ce qui se passe autour, le système croise plusieurs types de capteurs et d'informations énergétiques :

* **Température et pression** : permettent de vérifier que l'environnement intérieur reste respirable et vivable, et de détecter toute variation anormale ou chute de pression pouvant signaler une fuite ou un problème de confinement.
* **Luminosité** : mesure l'éclairage extérieur et intérieur pour suivre le cycle jour/nuit lunaire (14 jours de lumière / 14 jours d'obscurité) et adapter l'éclairage ou la gestion énergétique.
* **Gyroscope** : suit l'orientation et les mouvements angulaires / vibrations de la structure ou des équipements mobiles.
* **Ultrasons** : servent à détecter les distances, les déplacements et les mouvements dans la base et autour, afin d'aider à la navigation, à la proximité d'obstacles et à la sécurité des zones.
* **Panneaux solaires et stockage d'énergie** : alimentent la base (avec panneaux placés sur les zones les plus éclairées, batteries et réserves d'énergie pour tenir durant les nuits lunaires), ce qui rend la maîtrise de la consommation indispensable.

### Comment les mesures sont lues et exploitées

Les capteurs remontent leurs valeurs en continu vers le système de contrôle : chaque mesure physique est lue, vérifiée et accompagnée de son état de disponibilité (par exemple si un capteur est actif ou en panne). Plutôt que d'analyser chaque capteur isolément, toutes ces données sont regroupées pour donner une vision globale de l'état de la base et de ses abords.

![Capture d'écran](Capture%20d'%C3%A9cran%202026-12-03%20205900.png) 


### Vers l'entraînement de l'IA 

Entraînement de l'IA « Soy Luna »
L'entraînement de Soy Luna (détails d'architecture et d'activation disponibles dans le fichier dédié sur le dépôt) s'appuie sur un historique de plus de 10 ans de données (2035–2041, soit plus de 61 000 relevés découpés en 70 % train / 30 % test). L'objectif est de reproduire sur la Lune un environnement vivable inspiré des repères terrestres, tout en apprenant à juger si les conditions restent sûres (PAS PANIC / PANIC) à partir des capteurs et de leur état.

Lecture des courbes d'entraînement (28 époques)
Loss (à gauche) : l'erreur descend rapidement dès les premières époques et se maintient autour de très faibles valeurs (~0,002 à 0,007), avec des fluctuations ponctuelles (par exemple autour de l'époque 10 ou 13) liées aux mini-lots et aux cas de pannes/transitions.

Accuracy (à droite) : la précision dépasse rapidement les 99,8 % à 99,9 % aussi bien sur le Train que sur le Test, sans décrochage majeur du jeu de test par rapport à l'entraînement, ce qui montre une bonne généralisation.

Choix à 28 époques : la ligne verte marque le compromis retenu pour arrêter l'entraînement avant de pousser inutilement le nombre d'époques.

Toutes ces mesures — température, pression, luminosité, gyroscope, ultrasons, état des capteurs et contexte énergétique — alimentent ensuite l'**entraînement de l'IA**. Le modèle apprend ainsi à reconnaître les situations normales et à repérer ou anticiper les situations critiques (`PANIC` / `PAS PANIC`), même lorsqu'un capteur tombe en panne, afin de déclencher des alertes et d'aider à la décision avec une consommation minimale. 

![Capture d'écran](Capture%20d'%C3%A9cran%202026-12-04%20044109.png)  

## Notre Prototype de Base Lunaire LUNARSAFE

Voici notre prototype de test fonctionnel, assemblé pour valider l'acquisition, le traitement de l'IA (Edge-AI) et la communication en situation extrême :

[Voir la vidéo courte (YouTube Short)](https://youtube.com/shorts/kEUurthWgAE?feature=share)


![Prototype](photo%20proto.jpg)  
![STM32](stm32.webp)

### Consommation et empreinte embarquée sur STM32

Afin de garantir l'autonomie de la base lunaire durant les nuits de 14 jours, nous avons mesuré l'impact matériel et énergétique du système complet (capteurs + IA **Soy Luna** + module LoRa) :

* **Empreinte mémoire du modèle IA** : `996 octets` en RAM *(à relever dans le Build Analyzer de STM32CubeIDE ou le rapport X-CUBE-AI)*
 **Alimentation et consommation électrique** :courant moyen `[0.130] A`  pour la carte vide 

* **Impact sur l'autonomie** : compatible avec l'alimentation par panneaux solaires et le stockage sur batterie de la base

![Coso](coso.webp) 
![Conso 2](conso2.webp)  

## Tests et affichage sur l'interface web

Pour valider le fonctionnement de **LunarSafe** en conditions de test, les mesures remontées par le STM32 et transmises via LoRa sont centralisées et affichées sur une **interface web de supervision**.

### Ce qui est affiché en temps réel

* **Paramètres environnementaux et capteurs** : température, pression, luminosité, données gyroscopiques et mesures ultrasons (mouvements / distances dans la base et aux alentours), accompagnées de l'état de disponibilité des capteurs (`*_available`).
* **Contexte énergétique** : suivi de l'alimentation (panneaux solaires et batterie) pour vérifier que le système reste sobre et autonome.
* **Diagnostic de l'IA « Soy Luna »** : affichage de l'état prédit (`PAS PANIC` ou `PANIC`) afin d'alerter rapidement en cas d'écart critique ou de défaillance d'un capteur.

### Scénarios de test et validation

* **Fonctionnement nominal (`PAS PANIC`)** : les valeurs restent dans des plages vivables et stables ; l'interface confirme un état normal de la base.
* **Simulation d'une situation critique (`PANIC`)** : une variation brusque des paramètres ou un seuil critique déclenche une alerte visuelle sur le tableau de bord et la remontée d'information vers la station / relais.
* **Test de capteur défaillant** : lorsqu'un capteur est simulé comme indisponible, l'indicateur d'état le signale et l'IA continue de produire un diagnostic à partir des données traitées et imputées.

![Interface](interface.webp)  

> **Accès à l'interface web** : l'accès à l'interface de supervision nécessite une clé d'accès locale.
> NNSXS.QDLW3FHA7S3D7UHREVVES2EQJYII7WZRZKN4VSQ.WDIUN6XLV4QZI5IKFHE7YNIJ2SUQGQF33FYGGLYRSP2IGHWNLNKA
>
> ## Équipe et encadrement

* **Membres du groupe** :
  * Cherif BENNAI
  * Mahdi BAZIZ
  * Maram MEZLINI
  * Maïssa MEZLILI
  * Chadrack Honoré Loïc OKOGNA
  * Massylla SYLLA
  * Quentin CUCCHIARA
  * Aurélio DIAZ
* **Encadrement** :
  * Prof. Pietro M. FERREIRA (USMB / CROMA)
