# ARC - historique des modifications

## 3.7.1 (25 déc. 2026)
- Une taille de fenêtre changée à la main (menu Plugin Size ou coin tiré à la souris) vaut tant que la session est ouverte, même si la fenêtre est fermée puis rouverte. Elle n'est plus enregistrée : à la réouverture du projet, la fenêtre est à la taille par défaut.

## 3.7.0 (25 déc. 2026)
- La fenêtre s'ouvre tout de suite à la bonne taille : la taille par défaut choisie, jamais une autre avant.
- Une taille changée dans une fenêtre (menu Plugin Size ou coin tiré à la souris) est gardée, à la taille exacte, et enregistrée avec le projet.
- Default Size : une taille par défaut pour ce plugin (This Plugin) ou pour tous les plugins NINE HANDS | DSP (All My Plugins). Le dernier choix gagne : il s'applique à toutes les fenêtres, dans tous les projets.
- Un preset rappelé ou une annulation ne change jamais la taille d'une fenêtre.
- Coin en bas à droite pour agrandir ou réduire la fenêtre à la souris.

## 3.6.0 (25 déc. 2026)
- Presets dans un dossier : Load User Preset, Save User Preset et Preset Folder (clic sur la barre de presets ou clic droit) enregistrent et chargent autant de presets que voulu dans le dossier choisi, sous-dossiers compris. Un dossier par pédale, ou un seul pour toutes les pédales.
- Les anciens presets User 1 à 9 sont repris automatiquement dans ce dossier.
- Barre de presets : les flèches ◀ ▶ restent toujours affichées, même pendant un réglage, et parcourent les presets d'usine puis ceux du dossier.
- Le menu des presets s'ouvre centré sur la barre.
- L'écran des presets n'est plus jamais vide : le nom du preset reste affiché, suivi de « * » dès qu'un réglage a changé.
- Taille par défaut de la fenêtre : elle est gardée dans tous les cas (projet rouvert, chaîne ou preset rappelé), et les fenêtres déjà ouvertes la suivent.
- Un preset enregistré ne change plus BOW ni HOLD.
- Menus communs avec une majuscule à chaque mot.

## 3.5.0 (24 déc. 2026)
- Timbre, positions normale et harmonique, mesurées harmonique par harmonique.
- Nouvelle résonance de micro : bosse vers 2,3 kHz puis chute franche au-dessus de 4 kHz, comme une guitare enregistrée. Elle suit TONE.
- Voix NORMAL : fondamentale plus nette, octave plus présente, 3e harmonique réduite.
- Voix HARM et HARM+ : multiples impairs de l'harmonique accrochée bien plus présents entre 1,2 et 3 kHz ; HARM+ (octave + quinte) correspond à la position harmonique d'un vrai.
- Niveau tenu d'une note à l'autre quand une harmonique tombe sur la résonance ; volume moyen inchangé.

## 3.4.3 (24 déc. 2026)
- DISTANCE est maintenant un pur volume du son d'archet : le timbre, la saturation, l'attaque, le larsen et la hauteur ne changent plus avec la pédale. Avant, éloigner l'archet assombrissait le son et coupait le larsen, ce qui faisait basculer l'équilibre entre la note et son octave.
- Montée inchangée, progressive du silence à l'effet complet (2.0 mm) ; le volume suit la pédale plus directement, aussi entre deux notes.

## 3.4.2 (24 déc. 2026)
- Bends, vibrato des doigts et tige de vibrato suivis pendant toute la tenue de la note. Avant, dès que la vraie corde passait sous le seuil SENS, l'archet gardait une hauteur fixe et ignorait le geste.
- Corde presque muette : écoute dédiée, limitée aux alentours de la note tenue et débarrassée des bruits graves ; le bruit de fond de la guitare est appris au repos, et la note tenue ne bouge plus quand il ne reste que lui.
- Notes dont une harmonique domine : les mouvements restent suivis de proche en proche.
- Gestes rapides : hauteur plus réactive (retard d'environ 20 ms au lieu de 27) et amplitude mieux respectée ; coups de tige de ± 2 demi-tons suivis sur les cordes de guitare.
- LIFE s'efface pendant un bend ou un vibrato joué, puis revient doucement : le vibrato automatique ne se mélange plus à celui du guitariste.

## 3.4.1 (24 déc. 2026)
- DISTANCE : l'effet complet est à 2.0 mm (par défaut) et l'archet ne va plus jamais plus près. La zone entre 2.0 mm et le contact (son plus fort, saturé, corde qui frise) est retirée ; un projet enregistré dans cette zone revient à 2.0 mm.
- DISTANCE : montée plus douce et plus progressive, du silence à l'effet complet, sur toute la course de la pédale. Le son apparaît très doucement et arrive à l'effet complet sans à-coup ; mouvement plus souple même si la pédale est bougée vite.
- Presets d'usine : LIFE (vibrato automatique) nettement réduit. Classic Bow 30 → 8 %, Violin Swell 55 → 20 %, Ethereal Flute 40 → 12 %, Octave Choir 50 → 15 %, Fifth Shimmer 35 → 10 %, Buzz Drone 20 → 5 %, Slide Lead 40 → 10 %, Larsen 45 → 12 %. La valeur par défaut de LIFE passe à 8 %.

## 3.4.0 (24 déc. 2026)
- Nouveau réglage DISTANCE (réglage bleu du potard TONE), à piloter avec une pédale d'expression : approcher ou éloigner l'archet de la corde. Éloigné : plus doux, plus rond, jusqu'au silence. Près : plus fort, plus brillant, départ plus rapide, puis la corde frise au contact. À 2.0 mm (par défaut), le son est celui des versions précédentes.
- Pédale d'expression : MIDI Learn « Distance », course réelle de la pédale apprise automatiquement (butées exactes), mouvement lissé sans paliers, « Invert pedal direction » et « Reset pedal range » au clic droit. Changer de preset ne déplace pas la distance quand une pédale la pilote.
- Écran de corde : l'archet monte au-dessus de la corde quand il s'éloigne, se pose et s'illumine quand il s'approche.
- Suivi de hauteur entièrement refait, sur la base de celui d'Omi : plus de sauts d'octave ou de note pendant une note tenue, ni quand l'ancienne corde résonne encore sous la nouvelle. Une harmonique, une corde qui vibre par sympathie ou un bruit de main ne prend plus la place de la note jouée.
- Note trouvée environ deux fois plus vite dans le médium et l'aigu (environ 20 ms au lieu de 40).
- Accordages graves : suivi jusqu'au Do#1 (35 Hz) au lieu de Sol#1 ; 7 et 8 cordes.
- Quand la hauteur n'est pas sûre, ARC attend au lieu de jouer une fausse note.
- MIDI : un CC agit tout de suite sur le son, aussi pendant un rendu hors ligne du DAW. POSITION, TONE et BUZZ sont lissés (plus de craquement en les bougeant).
- Potards : plus de flou de mouvement ; repères et LED plus nets.
- Ligne d'état : elle remplace le nom du preset sans superposer les deux textes ; un changement de preset affiche directement son nom.
- Moteur environ quatre fois plus léger pour le processeur.

## 3.3.3 (20 déc. 2026)
- Nom de fabricant « Nine Hands DSP » au lieu de « NINE HANDS | DSP » : REAPER range désormais le plugin dans le dossier « Nine Hands DSP » (il coupait l'ancien nom au « | » et affichait « NINE HANDS »). Les projets existants retrouvent le plugin normalement.

## 3.3.2 (6 déc. 2026)
- Repère des potards : plus transparent (47 %) quand le potard est au minimum. Images (verres, repères, interrupteurs) toujours dessinées à 100 % d'opacité : JUCE les dessinait avec l'opacité de la dernière couleur choisie (texte ou trait semi-transparent), d'où des éléments qui changeaient de luminosité ou devenaient transparents.

## 3.3.1 (30 nov. 2026)
- Taille de la fenetre : a chaque ouverture d'un projet, d'une chaine ou d'un preset, la fenetre s'ouvre a la taille par defaut choisie (clic droit > Plugin size > Default size). Une taille choisie pour une seule fenetre reste valable jusqu'a la fermeture de REAPER.

