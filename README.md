# 🌕 LUNARSAFE — Survie intelligente en base lunaire sur STM32

## 1. Overview

Inspiré du thème de la **Nuit de l'Info 2018** (*« la survie en situation extrême »*), **LunarSafe** est un système conçu pour maintenir une base lunaire en vie — une étape clé avant d'aller plus loin dans l'espace, notamment vers Mars, dans la continuité des grands programmes lunaires internationaux et des réseaux de satellites en orbite autour de la Lune.

Sur la Lune, tout est extrême et peut basculer très vite : un **cycle jour/nuit de 14 jours terrestres** impose une gestion stricte de l'énergie et de la lumière (avec des panneaux solaires placés sur les zones les plus éclairées), tandis que l'environnement extérieur hostile (poussière lunaire, températures, sécurité des sorties extérieures pour la recherche) et les communications vers la Terre exigent une vigilance constante. À l'intérieur de la base, il faut préserver un environnement vivable (**température, pression, luminosité**) avec la consommation la plus faible possible.

Une simple lecture des données sur l'interface ne suffit plus face à des changements brusques. Avec **LunarSafe**, nous embarquons une **IA légère directement sur un microcontrôleur STM32** pour surveiller les paramètres en temps réel, anticiper les situations critiques, envoyer des alertes vers la Terre et optimiser les décisions avec un minimum d'énergie.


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

 ![Aperçu du projet](Téléchargements/lora.png) 

 ## Capteurs, mesures, énergie et lien avec l'IA

Pour surveiller la base lunaire et tout ce qui se passe autour, le système croise plusieurs types de capteurs et d'informations énergétiques :

* **Température et pression** : permettent de vérifier que l'environnement intérieur reste respirable et vivable, et de détecter toute variation anormale ou chute de pression pouvant signaler une fuite ou un problème de confinement.
* **Luminosité** : mesure l'éclairage extérieur et intérieur pour suivre le cycle jour/nuit lunaire (14 jours de lumière / 14 jours d'obscurité) et adapter l'éclairage ou la gestion énergétique.
* **Gyroscope** : suit l'orientation et les mouvements angulaires / vibrations de la structure ou des équipements mobiles.
* **Ultrasons** : servent à détecter les distances, les déplacements et les mouvements dans la base et autour, afin d'aider à la navigation, à la proximité d'obstacles et à la sécurité des zones.
* **Panneaux solaires et stockage d'énergie** : alimentent la base (avec panneaux placés sur les zones les plus éclairées, batteries et réserves d'énergie pour tenir durant les nuits lunaires), ce qui rend la maîtrise de la consommation indispensable.

### Comment les mesures sont lues et exploitées

Les capteurs remontent leurs valeurs en continu vers le système de contrôle : chaque mesure physique est lue, vérifiée et accompagnée de son état de disponibilité (par exemple si un capteur est actif ou en panne). Plutôt que d'analyser chaque capteur isolément, toutes ces données sont regroupées pour donner une vision globale de l'état de la base et de ses abords.

### Vers l'entraînement de l'IA

Toutes ces mesures — température, pression, luminosité, gyroscope, ultrasons, état des capteurs et contexte énergétique — alimentent ensuite l'**entraînement de l'IA**. Le modèle apprend ainsi à reconnaître les situations normales et à repérer ou anticiper les situations critiques (`PANIC` / `PAS PANIC`), même lorsqu'un capteur tombe en panne, afin de déclencher des alertes et d'aider à la décision avec une consommation minimale.


