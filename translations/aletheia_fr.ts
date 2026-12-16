<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="fr">
<context>
  <name>src/cli/main_cli.cpp</name>
  <message>
    <location filename="src/cli/main_cli.cpp" line="124"/>
    <source>Invalid value for %1: </source>
    <translation>Valeur non valide pour %1 : </translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="137"/>
    <source>Offline image background removal.</source>
    <translation>Suppression d'arrière-plan d'images hors ligne.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="141"/>
    <source>Show this help.</source>
    <translation>Affiche cette aide.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="144"/>
    <source>Show the version.</source>
    <translation>Affiche la version.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="147"/>
    <source>Output path or directory (default: _rembg_output for folders; next to the input for a single file).</source>
    <translation>Chemin ou dossier de sortie (par défaut : _rembg_output pour les dossiers ; à côté de l'entrée pour un fichier unique).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="148"/>
    <source>path</source>
    <translation>chemin</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="151"/>
    <source>Path to the ONNX model.</source>
    <translation>Chemin du modèle ONNX.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="152"/>
    <source>model.onnx</source>
    <translation>modèle.onnx</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="155"/>
    <source>Maximum input image size in megapixels (0 = no limit).</source>
    <translation>Taille maximale de l'image d'entrée en mégapixels (0 = sans limite).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="156"/>
    <source>N</source>
    <translation>N</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="159"/>
    <source>Output format (png, jpg, webp).</source>
    <translation>Format de sortie (png, jpg, webp).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="160"/>
    <source>format</source>
    <translation>format</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="164"/>
    <source>Number of images processed in parallel (1 = sequential).</source>
    <translation>Nombre d'images traitées en parallèle (1 = séquentiel).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="170"/>
    <source>JPEG/WebP quality (1-100).</source>
    <translation>Qualité JPEG/WebP (1-100).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="174"/>
    <source>PNG compression (0-9; 0 means no compression).</source>
    <translation>Compression PNG (0-9 ; 0 sans compression).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="178"/>
    <source>Alpha threshold (0-255).</source>
    <translation>Seuil alpha (0-255).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="182"/>
    <source>Make pixels below the alpha threshold transparent.</source>
    <translation>Rend transparents les pixels dont l'alpha est inférieur au seuil.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="185"/>
    <source>Edge refinement intensity (0-100).</source>
    <translation>Intensité de l'affinement des bords (0-100).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="189"/>
    <source>Add a sticker outline.</source>
    <translation>Ajoute un contour de sticker.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="192"/>
    <source>Sticker outline width (1-50 px).</source>
    <translation>Épaisseur du contour de sticker (1-50 px).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="196"/>
    <source>Sticker outline color (#RRGGBB).</source>
    <translation>Couleur du contour de sticker (#RRGGBB).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="197"/>
    <source>color</source>
    <translation>couleur</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="200"/>
    <source>Add a drop shadow.</source>
    <translation>Ajoute une ombre portée.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="203"/>
    <source>Shadow blur (0-80 px).</source>
    <translation>Flou de l'ombre (0-80 px).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="207"/>
    <source>Horizontal shadow offset (-100 to 100).</source>
    <translation>Décalage horizontal de l'ombre (-100 à 100).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="211"/>
    <source>Vertical shadow offset (-100 to 100).</source>
    <translation>Décalage vertical de l'ombre (-100 à 100).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="215"/>
    <source>Shadow opacity (0-100).</source>
    <translation>Opacité de l'ombre (0-100).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="219"/>
    <source>Solid output background (#RRGGBB).</source>
    <translation>Fond de sortie uni (#RRGGBB).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="223"/>
    <source>Final size: WIDTH or WIDTHxHEIGHT.</source>
    <translation>Taille finale : LARGEUR ou LARGEURxHAUTEUR.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="224"/>
    <source>WxH</source>
    <translation>WxH</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="227"/>
    <source>Final rotation (0, 90, 180 or 270 degrees).</source>
    <translation>Rotation finale (0, 90, 180 ou 270 degrés).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="231"/>
    <source>Normalized crop: x,y,width,height.</source>
    <translation>Recadrage normalisé : x,y,largeur,hauteur.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="232"/>
    <source>x,y,w,h</source>
    <translation>x,y,l,h</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="235"/>
    <source>Color removal instead of AI (#RRGGBB).</source>
    <translation>Suppression par couleur au lieu de l'IA (#RRGGBB).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="239"/>
    <source>Chroma key tolerance (0-100).</source>
    <translation>Tolérance du chroma key (0-100).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="243"/>
    <source>Remove only color connected to the image borders.</source>
    <translation>Supprime uniquement la couleur connectée aux bords de l'image.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="246"/>
    <source>Disable hard Pixel Art edges.</source>
    <translation>Désactive les bords nets du Pixel Art.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="249"/>
    <source>Chroma key despill (0-100).</source>
    <translation>Décontamination du chroma key (0-100).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="253"/>
    <source>Mask feather radius (0-5 px).</source>
    <translation>Adoucissement du masque (0-5 px).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="257"/>
    <source>Do not copy EXIF, GPS or other metadata.</source>
    <translation>Ne copie pas les métadonnées EXIF, GPS ni autres.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="260"/>
    <source>Mirror horizontally.</source>
    <translation>Miroir horizontal.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="263"/>
    <source>Mirror vertically.</source>
    <translation>Miroir vertical.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="266"/>
    <source>Crop transparent margins around the subject.</source>
    <translation>Recadre les marges transparentes autour du sujet.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="269"/>
    <source>Background image file (PNG/JPG).</source>
    <translation>Fichier image d'arrière-plan (PNG/JPG).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="270"/>
    <source>image</source>
    <translation>image</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="273"/>
    <source>Blurred original as background (radius 0-80 px).</source>
    <translation>Original flou en arrière-plan (rayon 0-80 px).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="274"/>
    <source>radius</source>
    <translation>rayon</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="277"/>
    <source>Preset: standard, ecommerce, sticker or portrait.</source>
    <translation>Préréglage : standard, ecommerce, sticker ou portrait.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="278"/>
    <source>name</source>
    <translation>nom</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="281"/>
    <source>Expand (+) or shrink (-) the alpha mask edge (-20 to 20 px).</source>
    <translation>Étend (+) ou réduit (-) le bord du masque alpha (-20 à 20 px).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="323"/>
    <source>input</source>
    <translation>entrée</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="324"/>
    <source>Image file or directory.</source>
    <translation>Fichier ou dossier d'images.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="326"/>
    <source>output</source>
    <translation>sortie</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="327"/>
    <source>Output directory (optional).</source>
    <translation>Dossier de sortie (facultatif).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="328"/>
    <source>[output]</source>
    <translation>[sortie]</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="330"/>
    <source>model</source>
    <translation>modèle</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="331"/>
    <source>ONNX model (optional).</source>
    <translation>Modèle ONNX (facultatif).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="332"/>
    <source>[model.onnx]</source>
    <translation>[modèle.onnx]</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="336"/>
    <source>
Examples:
  aletheia_cli ~/pictures ~/output
  aletheia_cli photo.png -o photo_rembg.png
  aletheia_cli ~/pictures --model u2net.onnx
  aletheia_cli ~/pictures -f jpg --quality 92 -j 4
  aletheia_cli sprite.png --chroma-key '#00ff00' --despill 80
  aletheia_cli photo.png --resize 1000x1000 --rotate 90
</source>
    <translation>
Exemples :
  aletheia_cli ~/pictures ~/output
  aletheia_cli photo.png -o photo_rembg.png
  aletheia_cli ~/pictures --model u2net.onnx
  aletheia_cli ~/pictures -f jpg --quality 92 -j 4
  aletheia_cli sprite.png --chroma-key '#00ff00' --despill 80
  aletheia_cli photo.png --resize 1000x1000 --rotate 90
</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="359"/>
    <source>The input file or folder is required.</source>
    <translation>Le fichier ou dossier d'entrée est requis.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="366"/>
    <source>Too many arguments. Use --help for usage.</source>
    <translation>Trop d'arguments. Utilisez --help pour l'aide.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="389"/>
    <source>The model must end in .onnx: </source>
    <translation>Le modèle doit se terminer par .onnx : </translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="400"/>
    <source>Input does not exist: </source>
    <translation>L'entrée n'existe pas : </translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="433"/>
    <source>use standard, ecommerce, sticker or portrait.</source>
    <translation>utilisez standard, ecommerce, sticker ou portrait.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="442"/>
    <source>Invalid output format: </source>
    <translation>Format de sortie non valide : </translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="444"/>
    <source>Use png, jpg or webp.</source>
    <translation>Utilisez png, jpg ou webp.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="453"/>
    <source>use an integer &gt;= 0 (0 = no limit).</source>
    <translation>utilisez un entier &gt;= 0 (0 = sans limite).</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="461"/>
    <source>use an integer between 1 and 100.</source>
    <translation>utilisez un entier entre 1 et 100.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="470"/>
    <source>use an integer between 0 and 9.</source>
    <translation>utilisez un entier entre 0 et 9.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="478"/>
    <source>use an integer between 0 and 255.</source>
    <translation>utilisez un entier entre 0 et 255.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="489"/>
    <source>use an integer between 0 and 100.</source>
    <translation>utilisez un entier entre 0 et 100.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="500"/>
    <source>use an integer between 1 and 50.</source>
    <translation>utilisez un entier entre 1 et 50.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="506"/>
    <source>use a #RRGGBB color.</source>
    <translation>utilisez une couleur #RRGGBB.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="523"/>
    <source>Invalid values for shadow options.</source>
    <translation>Valeurs non valides pour les options d'ombre.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="539"/>
    <source>Background options are mutually exclusive.</source>
    <translation>Les options d'arrière-plan sont mutuellement exclusives.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="561"/>
    <source>use an existing image file.</source>
    <translation>utilisez un fichier image existant.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="572"/>
    <source>use an integer between 0 and 80.</source>
    <translation>utilisez un entier entre 0 et 80.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="583"/>
    <source>use WIDTH or WIDTHxHEIGHT.</source>
    <translation>utilisez LARGEUR ou LARGEURxHAUTEUR.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="593"/>
    <source>use 0, 90, 180 or 270.</source>
    <translation>utilisez 0, 90, 180 ou 270.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="602"/>
    <source>use normalized x,y,width,height.</source>
    <translation>utilisez x,y,largeur,hauteur normalisés.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="616"/>
    <source>use an integer between -20 and 20.</source>
    <translation>utilisez un entier entre -20 et 20.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="653"/>
    <source>use an integer between 0 and 5.</source>
    <translation>utilisez un entier entre 0 et 5.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="665"/>
    <source>Chroma Key options require --chroma-key.</source>
    <translation>Les options Chroma Key requièrent --chroma-key.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="673"/>
    <source>Invalid number of jobs: </source>
    <translation>Nombre de tâches non valide : </translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="675"/>
    <source>. Use an integer &gt;= 1.</source>
    <translation>. Utilisez un entier &gt;= 1.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="684"/>
    <source>Model not found: </source>
    <translation>Modèle introuvable : </translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="694"/>
    <source>Input: </source>
    <translation>Entrée : </translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="697"/>
    <source>Model: </source>
    <translation>Modèle : </translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="700"/>
    <source>Output: </source>
    <translation>Sortie : </translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="728"/>
    <source>The output cannot overwrite the input file.</source>
    <translation>La sortie ne peut pas écraser le fichier d'entrée.</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="737"/>
    <source>Batch interrupted: </source>
    <translation>Lot interrompu : </translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="739"/>
    <source>Cancelled by user: </source>
    <translation>Annulé par l'utilisateur : </translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="740"/>
    <source>Completed: </source>
    <translation>Terminé : </translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="744"/>
    <source>errors</source>
    <translation>erreurs</translation>
  </message>
  <message>
    <location filename="src/cli/main_cli.cpp" line="747"/>
    <source>Errors:</source>
    <translation>Erreurs :</translation>
  </message>
</context>
<context>
  <name>src/core/batchprocessor.cpp</name>
  <message>
    <location filename="src/core/batchprocessor.cpp" line="58"/>
    <source>Cancelled by user</source>
    <translation>Annulé par l'utilisateur</translation>
  </message>
  <message>
    <location filename="src/core/batchprocessor.cpp" line="70"/>
    <source>Image exceeds the size limit (%1 MP &gt; %2 MP).</source>
    <translation>L'image dépasse la limite de taille (%1 MP &gt; %2 MP).</translation>
  </message>
  <message>
    <location filename="src/core/batchprocessor.cpp" line="81"/>
    <source>Failed to load the image</source>
    <translation>Échec du chargement de l'image</translation>
  </message>
  <message>
    <location filename="src/core/batchprocessor.cpp" line="109"/>
    <source>model unavailable</source>
    <translation>modèle indisponible</translation>
  </message>
  <message>
    <location filename="src/core/batchprocessor.cpp" line="125"/>
    <source>Failed to save the image</source>
    <translation>Échec de l'enregistrement de l'image</translation>
  </message>
  <message>
    <location filename="src/core/batchprocessor.cpp" line="135"/>
    <source>Model failure: %1</source>
    <translation>Échec du modèle : %1</translation>
  </message>
  <message>
    <location filename="src/core/batchprocessor.cpp" line="141"/>
    <source>Unknown model failure.</source>
    <translation>Échec de modèle inconnu.</translation>
  </message>
  <message>
    <location filename="src/core/batchprocessor.cpp" line="154"/>
    <source>Input directory does not exist: </source>
    <translation>Le dossier d'entrée n'existe pas : </translation>
  </message>
  <message>
    <location filename="src/core/batchprocessor.cpp" line="163"/>
    <source>Output path exists and is not a directory: </source>
    <translation>Le chemin de sortie existe et n'est pas un dossier : </translation>
  </message>
  <message>
    <location filename="src/core/batchprocessor.cpp" line="170"/>
    <source>Could not create output directory: </source>
    <translation>Impossible de créer le dossier de sortie : </translation>
  </message>
  <message>
    <location filename="src/core/batchprocessor.cpp" line="206"/>
    <source>This build does not support the requested format: </source>
    <translation>Cette compilation ne prend pas en charge le format demandé : </translation>
  </message>
  <message>
    <location filename="src/core/batchprocessor.cpp" line="221"/>
    <source>No images found in: </source>
    <translation>Aucune image trouvée dans : </translation>
  </message>
  <message>
    <location filename="src/core/batchprocessor.cpp" line="227"/>
    <source>Processing </source>
    <translation>Traitement </translation>
  </message>
  <message>
    <location filename="src/core/batchprocessor.cpp" line="229"/>
    <source> images...</source>
    <translation> images...</translation>
  </message>
  <message>
    <location filename="src/core/batchprocessor.cpp" line="369"/>
    <source>Input file does not exist: </source>
    <translation>Le fichier d'entrée n'existe pas : </translation>
  </message>
</context>
<context>
  <name>src/core/modelmanager.cpp</name>
  <message>
    <location filename="src/core/modelmanager.cpp" line="39"/>
    <source>Installed ✓</source>
    <translation>Installé ✓</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="41"/>
    <source>Incomplete</source>
    <translation>Incomplet</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="43"/>
    <source>Corrupt</source>
    <translation>Corrompu</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="47"/>
    <source>Available</source>
    <translation>Disponible</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="56"/>
    <source>Download</source>
    <translation>Télécharger</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="57"/>
    <source>Cancel</source>
    <translation>Annuler</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="58"/>
    <source>Delete from disk</source>
    <translation>Supprimer du disque</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="60"/>
    <source>Models are stored in: </source>
    <translation>Les modèles sont enregistrés dans : </translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="68"/>
    <source>Model catalog</source>
    <translation>Catalogue de modèles</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="72"/>
    <source>Larger models produce better cutouts (especially hair and fine edges), but take longer to process. Choose, download and the model becomes available in the Editor tab and in the CLI. All over HTTPS, with integrity checks when available.</source>
    <translation>Les modèles plus grands produisent de meilleurs détourages (notamment pour les cheveux et les bords fins), mais prennent plus de temps à traiter. Choisissez-en un, téléchargez-le et le modèle devient disponible dans l'onglet Éditeur et dans la CLI. Le tout via HTTPS, avec vérification d'intégrité lorsque disponible.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="82"/>
    <source>Model</source>
    <translation>Modèle</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="83"/>
    <source>Use case</source>
    <translation>Cas d'usage</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="84"/>
    <source>Size</source>
    <translation>Taille</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="85"/>
    <source>Status</source>
    <translation>État</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="104"/>
    <source>Refresh</source>
    <translation>Actualiser</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="156"/>
    <source>U²-Netp — fast</source>
    <translation>U²-Netp — rapide</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="157"/>
    <source>Lightweight model (~4.6 MB), ideal for testing and weaker machines. It is the program's default model.</source>
    <translation>Modèle léger (~4,6 Mo), idéal pour les tests et les machines modestes. C'est le modèle par défaut du programme.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="160"/>
    <source>Quick tests, weaker machines</source>
    <translation>Tests rapides, machines modestes</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="162"/>
    <source>Silueta — balanced</source>
    <translation>Silueta — équilibré</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="163"/>
    <source>Compressed U²-Net (~43 MB): quality close to the full model with a 4x smaller download.</source>
    <translation>U²-Net compressé (~43 Mo) : qualité proche du modèle complet avec un téléchargement 4 fois plus léger.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="166"/>
    <source>Balanced quality and size</source>
    <translation>Qualité et taille équilibrées</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="168"/>
    <source>U²-Net — maximum quality</source>
    <translation>U²-Net — qualité maximale</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="169"/>
    <source>Full model (~176 MB). Best general segmentation; slower on CPU.</source>
    <translation>Modèle complet (~176 Mo). Meilleure segmentation générale ; plus lent sur CPU.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="171"/>
    <source>Best general quality</source>
    <translation>Meilleure qualité générale</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="173"/>
    <source>U²-Net Human Seg — people</source>
    <translation>U²-Net Human Seg — personnes</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="174"/>
    <source>Specialized in people (~176 MB): portraits, group photos and footage with humans.</source>
    <translation>Spécialisé dans les personnes (~176 Mo) : portraits, photos de groupe et vidéos avec des humains.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="176"/>
    <source>People and portraits</source>
    <translation>Personnes et portraits</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="178"/>
    <source>ISNet General Use — better edges</source>
    <translation>ISNet Usage général — bords plus nets</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="179"/>
    <source>ISNet generation (~178 MB), typically with cleaner edges and less residue than U²-Net.</source>
    <translation>Génération ISNet (~178 Mo), généralement avec des bords plus propres et moins de résidus que U²-Net.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="181"/>
    <source>Cleaner edges, general use</source>
    <translation>Contours plus nets, usage général</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="183"/>
    <source>ISNet Anime — illustration</source>
    <translation>ISNet Anime — illustration</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="184"/>
    <source>Optimized for anime/illustration (~176 MB): keeps lines and flat areas intact.</source>
    <translation>Optimisé pour l'anime/l'illustration (~176 Mo) : conserve les lignes et les à-plats intacts.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="186"/>
    <source>Anime and illustrations</source>
    <translation>Anime et illustrations</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="188"/>
    <source>BRIA RMBG-1.4 — high definition</source>
    <translation>BRIA RMBG-1.4 — haute définition</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="189"/>
    <source>Modern model from BRIA AI (~176 MB): excellent precision in hair, pets and fine studio cutouts.</source>
    <translation>Modèle moderne de BRIA AI (~176 Mo) : excellente précision sur les cheveux, les animaux et les détourages fins de studio.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="193"/>
    <source>Hair, pets, studio cutouts</source>
    <translation>Cheveux, animaux, détourages studio</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="195"/>
    <source>BRIA RMBG-2.0 — maximum precision</source>
    <translation>BRIA RMBG-2.0 — précision maximale</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="196"/>
    <source>Latest version from BRIA AI (~977 MB): professional-grade segmentation with highest accuracy on complex details.</source>
    <translation>Dernière version de BRIA AI (~977 Mo) : segmentation de niveau professionnel avec la plus grande précision sur les détails complexes.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="200"/>
    <source>Highest precision (very large)</source>
    <translation>Précision maximale (très grand)</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="202"/>
    <source>BiRefNet — state of the art</source>
    <translation>BiRefNet — état de l'art</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="203"/>
    <source>Bilateral Reference Network (~928 MB): maximum fidelity and microscopic detail on edges.</source>
    <translation>Bilateral Reference Network (~928 Mo) : fidélité maximale et détails microscopiques sur les bords.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="207"/>
    <source>Maximum edge fidelity (very large)</source>
    <translation>Fidélité maximale des contours (très grand)</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="237"/>
    <source>Recommended</source>
    <translation>Recommandé</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="252"/>
    <source>Verifying…</source>
    <translation>Vérification…</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="258"/>
    <source>Size: %1 of %2</source>
    <translation>Taille : %1 sur %2</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="262"/>
    <source>Unexpected size: %1 (expected %2)</source>
    <translation>Taille inattendue : %1 (attendu %2)</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="267"/>
    <source>Verifying integrity (SHA256)…</source>
    <translation>Vérification de l'intégrité (SHA256)…</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="371"/>
    <source>Verified ✓</source>
    <translation>Vérifié ✓</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="377"/>
    <source>Installed.</source>
    <translation>Installé.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="378"/>
    <source>Integrity verified (SHA256).</source>
    <translation>Intégrité vérifiée (SHA256).</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="381"/>
    <source>Incomplete file: %1 of %2.</source>
    <translation>Fichier incomplet : %1 sur %2.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="386"/>
    <source>Corrupt file: SHA256 or size does not match the expected value. Download it again.</source>
    <translation>Fichier corrompu : le SHA256 ou la taille ne correspond pas à la valeur attendue. Retéléchargez-le.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="389"/>
    <source>Model not installed.</source>
    <translation>Modèle non installé.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="437"/>
    <source>Error: not enough free disk space (%1 needed, %2 available).</source>
    <translation>Erreur : espace disque libre insuffisant (%1 requis, %2 disponibles).</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="458"/>
    <source>Error: could not write to </source>
    <translation>Erreur : impossible d'écrire dans </translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="505"/>
    <source>Resuming download… </source>
    <translation>Reprise du téléchargement… </translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="505"/>
    <source>Downloading </source>
    <translation>Téléchargement </translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="522"/>
    <source>Downloading… %1 / %2 (%3%)</source>
    <translation>Téléchargement… %1 / %2 (%3 %)</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="527"/>
    <source>Downloading… </source>
    <translation>Téléchargement… </translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="576"/>
    <source> — disk full or permission denied.</source>
    <translation> — disque plein ou permission refusée.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="622"/>
    <source>Download cancelled.</source>
    <translation>Téléchargement annulé.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="623"/>
    <source>Download error: </source>
    <translation>Erreur de téléchargement : </translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="631"/>
    <source>Error: SHA256 verification failed (file corrupted or tampered with on the server). Download rejected and deleted.</source>
    <translation>Erreur : échec de la vérification SHA256 (fichier corrompu ou altéré sur le serveur). Téléchargement refusé et supprimé.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="642"/>
    <source>Error: unexpected size (%1 bytes, expected %2). Download rejected and deleted.</source>
    <translation>Erreur : taille inattendue (%1 octets, attendu %2). Téléchargement refusé et supprimé.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="656"/>
    <source>Error: could not replace the existing model.</source>
    <translation>Erreur : impossible de remplacer le modèle existant.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="663"/>
    <source>Model installed: </source>
    <translation>Modèle installé : </translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="671"/>
    <source>Error: could not finalize </source>
    <translation>Erreur : impossible de finaliser </translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="687"/>
    <source>Delete model</source>
    <translation>Supprimer le modèle</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="688"/>
    <source>Delete "%1" from disk? This cannot be undone.</source>
    <translation>Supprimer « %1 » du disque ? Cette action est irréversible.</translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="712"/>
    <source>Removed: </source>
    <translation>Supprimés : </translation>
  </message>
  <message>
    <location filename="src/core/modelmanager.cpp" line="716"/>
    <source>Could not remove: </source>
    <translation>Impossible de supprimer : </translation>
  </message>
</context>
<context>
  <name>src/gui/batchtabcontroller.cpp</name>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="52"/>
    <source>Batch Processing</source>
    <translation>Traitement par lots</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="54"/>
    <source>Process entire folders of images without freezing your computer. Cutout images are saved automatically.</source>
    <translation>Traite des dossiers entiers d'images sans geler votre ordinateur. Les images détourées sont enregistrées automatiquement.</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="73"/>
    <source>Select or drop a folder with images...</source>
    <translation>Sélectionnez ou déposez un dossier avec des images...</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="75"/>
    <source>Choose folder...</source>
    <translation>Choisir un dossier...</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="78"/>
    <source>Source folder:</source>
    <translation>Dossier source :</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="87"/>
    <source>Save to...</source>
    <translation>Enregistrer sous...</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="90"/>
    <source>Destination folder:</source>
    <translation>Dossier de destination :</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="101"/>
    <source>Ready</source>
    <translation>Prêt</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="104"/>
    <source>No source folder selected.</source>
    <translation>Aucun dossier source sélectionné.</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="106"/>
    <source>Batch ready summary</source>
    <translation>Récapitulatif du lot prêt</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="119"/>
    <source>Process batch</source>
    <translation>Traiter le lot</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="126"/>
    <source>Open output folder</source>
    <translation>Ouvrir le dossier de sortie</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="143"/>
    <source>No batch processed yet.</source>
    <translation>Aucun lot traité pour l'instant.</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="145"/>
    <source>Batch summary</source>
    <translation>Résumé du lot</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="153"/>
    <source>Show processing log ▾</source>
    <translation>Afficher le journal de traitement ▾</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="157"/>
    <source>Show processing log</source>
    <translation>Afficher le journal de traitement</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="173"/>
    <source>Hide processing log ▴</source>
    <translation>Masquer le journal de traitement ▴</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="210"/>
    <source>The source folder does not exist.</source>
    <translation>Le dossier source n'existe pas.</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="228"/>
    <source>Color key</source>
    <translation>Clé chromatique</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="234"/>
    <source>AI · %1</source>
    <translation>IA · %1</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="237"/>
    <source>%1 image(s) ready · output: %2 · format: %3 · %4</source>
    <translation>%1 image(s) prête(s) · sortie : %2 · format : %3 · %4</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="260"/>
    <source>%1/%2 done · %3 OK · %4 failed</source>
    <translation>%1/%2 fait · %3 OK · %4 échoué</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="308"/>
    <source>Choose image folder</source>
    <translation>Choisir un dossier d'images</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="316"/>
    <source>Choose destination folder</source>
    <translation>Choisir le dossier de destination</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="328"/>
    <source>Cancellation requested; finishing the current image...</source>
    <translation>Annulation demandée ; fin de l'image en cours...</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="334"/>
    <source>Warning</source>
    <translation>Avertissement</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="335"/>
    <source>Select a folder first.</source>
    <translation>Sélectionnez d'abord un dossier.</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="353"/>
    <source>Format %1 is not supported by this Qt installation (on Linux install the 'qt6-image-formats-plugins' package).</source>
    <translation>Le format %1 n'est pas pris en charge par cette installation de Qt (sous Linux, installez le paquet 'qt6-image-formats-plugins').</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="367"/>
    <source>Error</source>
    <translation>Erreur</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="368"/>
    <source>Could not create the output directory:
</source>
    <translation>Impossible de créer le dossier de sortie :
</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="377"/>
    <source>No images found in the folder.</source>
    <translation>Aucune image trouvée dans le dossier.</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="397"/>
    <source>The model file could not be found:
</source>
    <translation>Le fichier du modèle est introuvable :
</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="422"/>
    <source>Cancel batch</source>
    <translation>Annuler le lot</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="431"/>
    <source>Processing %1 file(s)</source>
    <translation>Traitement de %1 fichier(s)</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="459"/>
    <source>ONNX error: </source>
    <translation>Erreur ONNX : </translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="460"/>
    <source>Unknown error processing the image</source>
    <translation>Erreur inconnue lors du traitement de l'image</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="538"/>
    <source>Cancelled</source>
    <translation>Annulé</translation>
  </message>
  <message>
    <location filename="src/gui/batchtabcontroller.cpp" line="539"/>
    <source>Completed</source>
    <translation>Terminé</translation>
  </message>
</context>
<context>
  <name>src/gui/emptystatecard.cpp</name>
  <message>
    <location filename="src/gui/emptystatecard.cpp" line="37"/>
    <source>Drag and drop an image here</source>
    <translation>Glissez-déposez une image ici</translation>
  </message>
  <message>
    <location filename="src/gui/emptystatecard.cpp" line="45"/>
    <source>PNG, JPG, WebP, BMP or TIFF • 100% local and private</source>
    <translation>PNG, JPG, WebP, BMP ou TIFF • 100 % local et privé</translation>
  </message>
  <message>
    <location filename="src/gui/emptystatecard.cpp" line="57"/>
    <source>Open image (Ctrl+O)</source>
    <translation>Ouvrir une image (Ctrl+O)</translation>
  </message>
  <message>
    <location filename="src/gui/emptystatecard.cpp" line="63"/>
    <source>Paste (Ctrl+V)</source>
    <translation>Coller (Ctrl+V)</translation>
  </message>
  <message>
    <location filename="src/gui/emptystatecard.cpp" line="68"/>
    <source>Manage models</source>
    <translation>Gérer les modèles</translation>
  </message>
  <message>
    <location filename="src/gui/emptystatecard.cpp" line="72"/>
    <source>Download or verify an ONNX model</source>
    <translation>Télécharger ou vérifier un modèle ONNX</translation>
  </message>
</context>
<context>
  <name>src/gui/helpwidget.cpp</name>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="208"/>
    <source>100% local</source>
    <translation>100% local</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="219"/>
    <source>Local background editor</source>
    <translation>Éditeur d'arrière-plan local</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="226"/>
    <source>100% Local and Private — your images are processed on your computer and never uploaded. Ideal for personal photos, documents and sprites.</source>
    <translation>100 % local et privé — vos images sont traitées sur votre ordinateur et ne sont jamais envoyées. Idéal pour les photos personnelles, les documents et les sprites.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="232"/>
    <source>Quick start</source>
    <translation>Démarrage rapide</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="233"/>
    <source>Removal modes</source>
    <translation>Modes de suppression</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="234"/>
    <source>Refine &amp; export</source>
    <translation>Affiner et exporter</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="235"/>
    <source>Batch &amp; models</source>
    <translation>Lot et modèles</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="236"/>
    <source>Shortcuts</source>
    <translation>Raccourcis</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="237"/>
    <source>Formats</source>
    <translation>Formats</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="238"/>
    <source>FAQ</source>
    <translation>FAQ</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="243"/>
    <source>On this page:</source>
    <translation>Sur cette page :</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="275"/>
    <source>Quick 4-Step Workflow</source>
    <translation>Flux de travail en 4 étapes</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="278"/>
    <source>Open or Paste</source>
    <translation>Ouvrir ou Coller</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="279"/>
    <source>Drag an image, press &lt;b&gt;Ctrl+O&lt;/b&gt; or paste with &lt;b&gt;Ctrl+V&lt;/b&gt;.</source>
    <translation>Faites glisser une image, appuyez sur &lt;b&gt;Ctrl+O&lt;/b&gt; ou collez avec &lt;b&gt;Ctrl+V&lt;/b&gt;.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="280"/>
    <source>Choose the Mode</source>
    <translation>Choisissez le mode</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="281"/>
    <source>&lt;b&gt;AI&lt;/b&gt; for photos; &lt;b&gt;Color (Chroma Key)&lt;/b&gt; for Pixel Art. Press &lt;b&gt;Ctrl+D&lt;/b&gt; to run.</source>
    <translation>&lt;b&gt;IA&lt;/b&gt; pour les photos ; &lt;b&gt;Couleur (Chroma Key)&lt;/b&gt; pour le Pixel Art. Appuyez sur &lt;b&gt;Ctrl+D&lt;/b&gt; pour lancer.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="282"/>
    <source>Touch Up &amp; Effects</source>
    <translation>Retouche et effets</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="283"/>
    <source>Brush (Restore/Erase), Auto-Crop, Sticker, Shadow. &lt;b&gt;Ctrl+Z&lt;/b&gt; undoes.</source>
    <translation>Pinceau (Restaurer/Effacer), Recadrage auto, Sticker, Ombre. &lt;b&gt;Ctrl+Z&lt;/b&gt; annule.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="284"/>
    <source>Save or Drag-Out</source>
    <translation>Enregistrer ou Glisser-Déposer</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="285"/>
    <source>&lt;b&gt;Ctrl+S&lt;/b&gt; saves, &lt;b&gt;Ctrl+C&lt;/b&gt; copies, or drag the result to another app.</source>
    <translation>&lt;b&gt;Ctrl+S&lt;/b&gt; enregistre, &lt;b&gt;Ctrl+C&lt;/b&gt; copie, ou faites glisser le résultat vers une autre application.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="303"/>
    <source>Which Removal Mode to Choose?</source>
    <translation>Quel mode de suppression choisir ?</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="315"/>
    <source>AI Mode (Neural Network)</source>
    <translation>Mode IA (réseau neuronal)</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="316"/>
    <source>For real photos, products, people and pets. Analyzes complex shapes and hair. Extra models (BRIA RMBG, BiRefNet, ISNet) in the &lt;b&gt;Models&lt;/b&gt; tab. GPU via CUDA/DirectML when available.</source>
    <translation>Pour les vraies photos, produits, personnes et animaux. Analyse les formes complexes et les cheveux. Modèles supplémentaires (BRIA RMBG, BiRefNet, ISNet) dans l'onglet &lt;b&gt;Modèles&lt;/b&gt;. GPU via CUDA/DirectML si disponible.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="318"/>
    <source>Color Mode / Chroma Key (Pixel Art)</source>
    <translation>Mode Couleur / Chroma Key (Pixel Art)</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="319"/>
    <source>For &lt;b&gt;Pixel Art&lt;/b&gt;, sprites (magenta #FF00FF background), flat-color logos. Auto-detects corner color (&lt;b&gt;Detect background&lt;/b&gt;), 100% crisp edges, instant execution.</source>
    <translation>Pour le &lt;b&gt;Pixel Art&lt;/b&gt;, les sprites (fond magenta #FF00FF) et les logos à aplats. Détecte la couleur des coins (&lt;b&gt;Détecter l'arrière-plan&lt;/b&gt;), bords nets à 100 %, exécution instantanée.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="333"/>
    <source>Tools &amp; Features</source>
    <translation>Outils et fonctionnalités</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="344"/>
    <source>Auto-Crop</source>
    <translation>Recadrage auto</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="345"/>
    <source>Crops empty transparent margins around the subject.</source>
    <translation>Supprime les marges transparentes vides autour du sujet.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="346"/>
    <source>Drag Result</source>
    <translation>Glisser le résultat</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="347"/>
    <source>Drag the PNG straight into Photoshop, Discord or folders.</source>
    <translation>Faites glisser le PNG directement vers Photoshop, Discord ou des dossiers.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="348"/>
    <source>Compare Mode</source>
    <translation>Mode comparaison</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="349"/>
    <source>Interactive before/after slider in real time.</source>
    <translation>Curseur interactif avant/après en temps réel.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="350"/>
    <source>Sticker / Shadow</source>
    <translation>Sticker / Ombre</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="351"/>
    <source>Adjustable sticker outline and drop shadow.</source>
    <translation>Contour de sticker et ombre portée réglables.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="352"/>
    <source>Light/Dark Theme</source>
    <translation>Thème clair/sombre</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="353"/>
    <source>Toggle in the header; preference is saved.</source>
    <translation>À activer dans l'en-tête ; la préférence est enregistrée.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="354"/>
    <source>View Mask</source>
    <translation>Voir le masque</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="355"/>
    <source>&lt;b&gt;Ctrl+M&lt;/b&gt; shows only the alpha mask channel.</source>
    <translation>&lt;b&gt;Ctrl+M&lt;/b&gt; affiche uniquement le canal alpha du masque.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="378"/>
    <source>Keyboard Shortcuts (complete)</source>
    <translation>Raccourcis clavier (complet)</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="381"/>
    <source>open image</source>
    <translation>ouvrir une image</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="382"/>
    <source>paste from clipboard</source>
    <translation>coller depuis le presse-papier</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="383"/>
    <source>remove background (AI or Color)</source>
    <translation>supprimer l'arrière-plan (IA ou Couleur)</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="384"/>
    <source>save result</source>
    <translation>enregistrer le résultat</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="385"/>
    <source>copy result</source>
    <translation>copier le résultat</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="386"/>
    <source>copy (alternate)</source>
    <translation>copier (alternative)</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="387"/>
    <source>undo brush / removal</source>
    <translation>annuler le pinceau / la suppression</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="388"/>
    <source>redo</source>
    <translation>rétablir</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="389"/>
    <source>redo (alternate)</source>
    <translation>rétablir (alternative)</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="390"/>
    <source>toggle alpha mask view</source>
    <translation>afficher/masquer le masque alpha</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="391"/>
    <source>zoom at cursor</source>
    <translation>zoom au curseur</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="392"/>
    <source>zoom in / out</source>
    <translation>zoom avant / arrière</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="393"/>
    <source>zoom in</source>
    <translation>zoom avant</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="394"/>
    <source>zoom actual pixels (1:1)</source>
    <translation>zoom pixels réels (1:1)</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="395"/>
    <source>fit to workspace</source>
    <translation>ajuster à l'espace de travail</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="396"/>
    <source>brush smaller / larger</source>
    <translation>pinceau plus petit / plus grand</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="397"/>
    <source>open this Help tab</source>
    <translation>ouvrir cet onglet Aide</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="398"/>
    <source>quit</source>
    <translation>quitter</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="412"/>
    <source>Image Formats</source>
    <translation>Formats d'image</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="427"/>
    <source>Input</source>
    <translation>Entrée</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="429"/>
    <source>Output</source>
    <translation>Sortie</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="431"/>
    <source>Extra (with plugin)</source>
    <translation>Extra (avec plugin)</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="446"/>
    <source>Extra formats require the &lt;code&gt;qt6-image-formats-plugins&lt;/code&gt; package (Linux: &lt;code&gt;sudo apt install qt6-image-formats-plugins&lt;/code&gt;).</source>
    <translation>Extra formats require the &lt;code&gt;qt6-image-formats-plugins&lt;/code&gt; package (Linux: &lt;code&gt;sudo apt install qt6-image-formats-plugins&lt;/code&gt;).</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="452"/>
    <source>Batch Processing &amp; CLI</source>
    <translation>Traitement par lots et CLI</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="472"/>
    <source>The &lt;b&gt;Batch&lt;/b&gt; tab converts whole folders in the GUI. The CLI provides the same engine for scripts and servers. Ctrl+C stops the batch cleanly (already processed images are kept).</source>
    <translation>L'onglet &lt;b&gt;Lot&lt;/b&gt; convertit des dossiers entiers dans l'interface graphique. La CLI fournit le même moteur pour les scripts et les serveurs. Ctrl+C arrête le lot proprement (les images déjà traitées sont conservées).</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="474"/>
    <source>Tip: use -j N to process N images in parallel.</source>
    <translation>Astuce : utilisez -j N pour traiter N images en parallèle.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="483"/>
    <source>Are the edges blurry?</source>
    <translation>Les bords sont-ils flous ?</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="484"/>
    <source>Try a high-precision model in the Models tab (BRIA RMBG 2.0 or BiRefNet). For Pixel Art, always use Color/Chroma Key mode with 0% tolerance.</source>
    <translation>Essayez un modèle haute précision dans l'onglet Modèles (BRIA RMBG 2.0 ou BiRefNet). Pour le Pixel Art, utilisez toujours le mode Couleur/Chroma Key avec 0 % de tolérance.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="485"/>
    <source>Can I use a GPU?</source>
    <translation>Puis-je utiliser un GPU ?</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="486"/>
    <source>Yes — if ONNX Runtime has CUDA/DirectML, the app uses it automatically. Force with &lt;code&gt;ALETHEIA_PROVIDER=cuda&lt;/code&gt; (or dml/coreml/cpu).</source>
    <translation>Oui — si ONNX Runtime dispose de CUDA/DirectML, l'application l'utilise automatiquement. Forcez avec &lt;code&gt;ALETHEIA_PROVIDER=cuda&lt;/code&gt; (ou dml/coreml/cpu).</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="487"/>
    <source>Where are downloaded models stored?</source>
    <translation>Où sont stockés les modèles téléchargés ?</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="488"/>
    <source>In &lt;code&gt;~/.local/share/aletheia/models&lt;/code&gt; (Linux), &lt;code&gt;%APPDATA%\aletheia\models&lt;/code&gt; (Windows) or Application Support (macOS). Auto-detected by both GUI and CLI.</source>
    <translation>Dans &lt;code&gt;~/.local/share/aletheia/models&lt;/code&gt; (Linux), &lt;code&gt;%APPDATA%\aletheia\models&lt;/code&gt; (Windows) ou Application Support (macOS). Détectés automatiquement par l'interface graphique et la CLI.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="489"/>
    <source>How to batch-process a folder?</source>
    <translation>Comment traiter tout un dossier par lot ?</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="490"/>
    <source>Open the &lt;b&gt;Batch&lt;/b&gt; tab, pick input/output folders, and process. Or use the CLI: &lt;code&gt;aletheia_cli input_folder -o output_folder -j 4&lt;/code&gt;.</source>
    <translation>Ouvrez l'onglet &lt;b&gt;Lot&lt;/b&gt;, choisissez les dossiers d'entrée/sortie et lancez le traitement. Ou utilisez la CLI : &lt;code&gt;aletheia_cli input_folder -o output_folder -j 4&lt;/code&gt;.</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="491"/>
    <source>Transparent background — can't detect color?</source>
    <translation>Arrière-plan transparent — couleur impossible à détecter ?</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="492"/>
    <source>The &lt;b&gt;Detect background&lt;/b&gt; button ignores transparent pixels and finds the dominant opaque color. If the image is 100% transparent, the default is magenta (#FF00FF).</source>
    <translation>Le bouton &lt;b&gt;Détecter l'arrière-plan&lt;/b&gt; ignore les pixels transparents et trouve la couleur opaque dominante. Si l'image est 100 % transparente, la valeur par défaut est magenta (#FF00FF).</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="518"/>
    <source>by</source>
    <translation>par</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="520"/>
    <source>GitHub Repository</source>
    <translation>Dépôt GitHub</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="521"/>
    <source>Report an Issue</source>
    <translation>Signaler un problème</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="522"/>
    <source>Releases / What's New</source>
    <translation>Versions / Nouveautés</translation>
  </message>
  <message>
    <location filename="src/gui/helpwidget.cpp" line="545"/>
    <source>U²-Net / IS-Net / BiRefNet models · ONNX files by </source>
    <translation>Modèles U²-Net / IS-Net / BiRefNet · Fichiers ONNX par </translation>
  </message>
</context>
<context>
  <name>src/gui/inferenceworker.cpp</name>
  <message>
    <location filename="src/gui/inferenceworker.cpp" line="104"/>
    <source>Failure: </source>
    <translation>Échec : </translation>
  </message>
  <message>
    <location filename="src/gui/inferenceworker.cpp" line="105"/>
    <source>Unknown error during inference.</source>
    <translation>Erreur inconnue pendant l'inférence.</translation>
  </message>
  <message>
    <location filename="src/gui/inferenceworker.cpp" line="106"/>
    <source>Inference cancelled by user.</source>
    <translation>Inférence annulée par l'utilisateur.</translation>
  </message>
</context>
<context>
  <name>src/gui/mainwindow.cpp</name>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="187"/>
    <source>No image selected</source>
    <translation>Aucune image sélectionnée</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="189"/>
    <source>No image</source>
    <translation>Aucune image</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="196"/>
    <source>Open image</source>
    <translation>Ouvrir une image</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="199"/>
    <source>Remove background</source>
    <translation>Supprimer l'arrière-plan</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="200"/>
    <source>Save image</source>
    <translation>Enregistrer l'image</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="203"/>
    <source>Browse...</source>
    <translation>Parcourir...</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="204"/>
    <source>Undo</source>
    <translation>Annuler</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="205"/>
    <source>Redo</source>
    <translation>Rétablir</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="207"/>
    <source>Drag result</source>
    <translation>Glisser le résultat</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="208"/>
    <source>Revert to original</source>
    <translation>Rétablir l'original</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="214"/>
    <source>Refine edges</source>
    <translation>Affiner les bords</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="216"/>
    <source>Clean noise</source>
    <translation>Nettoyer le bruit</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="217"/>
    <source>Sticker outline</source>
    <translation>Contour de sticker</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="220"/>
    <source>Drop shadow</source>
    <translation>Ombre portée</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="229"/>
    <source>Detect background</source>
    <translation>Détecter l'arrière-plan</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="231"/>
    <source>Connected only (Wand)</source>
    <translation>Uniquement connecté (Baguette)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="232"/>
    <source>Pixel Art mode (sharp edges)</source>
    <translation>Mode Pixel Art (bords nets)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="235"/>
    <source>Remove background color</source>
    <translation>Supprimer la couleur d'arrière-plan</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="241"/>
    <source>Preserve metadata (EXIF)</source>
    <translation>Conserver les métadonnées (EXIF)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="403"/>
    <source>Reverted to original image.</source>
    <translation>Retour à l'image d'origine.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="466"/>
    <source>(empty)</source>
    <translation>(vide)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="478"/>
    <source>Clear list</source>
    <translation>Vider la liste</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="494"/>
    <source>The file no longer exists:
</source>
    <translation>Le fichier n'existe plus :
</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="503"/>
    <source>Images (*.png *.jpg *.jpeg *.bmp *.webp *.tiff)</source>
    <translation>Images (*.png *.jpg *.jpeg *.bmp *.webp *.tiff)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="514"/>
    <source>Could not load:
</source>
    <translation>Impossible de charger :
</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="519"/>
    <source>

The .%1 format requires the 'qt6-image-formats-plugins' package (HEIC/AVIF/WebP).</source>
    <translation>

Le format .%1 nécessite le paquet 'qt6-image-formats-plugins' (HEIC/AVIF/WebP).</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="533"/>
    <source>Large image</source>
    <translation>Image volumineuse</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="534"/>
    <source>This image is %1 MP. Processing may be slow and use a lot of RAM. Consider resizing it first.</source>
    <translation>Cette image fait %1 MP. Le traitement peut être lent et utiliser beaucoup de RAM. Envisagez de la redimensionner d'abord.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="565"/>
    <source>Loaded: </source>
    <translation>Chargée : </translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="571"/>
    <source>Load ONNX model</source>
    <translation>Charger un modèle ONNX</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="586"/>
    <source>Model set: </source>
    <translation>Modèle défini : </translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="597"/>
    <source>Preloading model...</source>
    <translation>Préchargement du modèle...</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="620"/>
    <source>Choose background color</source>
    <translation>Choisir la couleur d'arrière-plan</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="632"/>
    <source>Choose background image</source>
    <translation>Choisir une image d'arrière-plan</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="651"/>
    <source>Open an image first.</source>
    <translation>Ouvrez d'abord une image.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="658"/>
    <source>Cancellation requested.</source>
    <translation>Annulation demandée.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="667"/>
    <source>Batch cancellation requested.</source>
    <translation>Annulation du lot demandée.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="679"/>
    <source>Removing background...</source>
    <translation>Suppression de l'arrière-plan...</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="708"/>
    <source>Result from a previous image ignored.</source>
    <translation>Résultat d'une image précédente ignoré.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="722"/>
    <source>Failed to remove the background:
</source>
    <translation>Échec de la suppression de l'arrière-plan :
</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="742"/>
    <source>Background removed.</source>
    <translation>Arrière-plan supprimé.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="764"/>
    <source>Remove the background first.</source>
    <translation>Supprimez d'abord l'arrière-plan.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="792"/>
    <source>Extension adjusted to the chosen format: </source>
    <translation>Extension ajustée au format choisi : </translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="797"/>
    <source>Format %1 is not supported by this Qt installation (on Linux install the 'qt6-image-formats-plugins' package). Use PNG instead.</source>
    <translation>Le format %1 n'est pas pris en charge par cette installation de Qt (sous Linux, installez le paquet 'qt6-image-formats-plugins'). Utilisez PNG.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="806"/>
    <source>Alpha-less format: white background applied on save.</source>
    <translation>Format sans alpha : fond blanc appliqué à l'enregistrement.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="821"/>
    <source>Processing image for save...</source>
    <translation>Traitement de l'image pour l'enregistrement...</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="857"/>
    <source>Could not save:
</source>
    <translation>Impossible d'enregistrer :
</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="864"/>
    <source>OK</source>
    <translation>OK</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="865"/>
    <source>Saved:
</source>
    <translation>Enregistrée :
</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="867"/>
    <source>Image saved: </source>
    <translation>Image enregistrée : </translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="925"/>
    <source>Failed to prepare image for clipboard.</source>
    <translation>Échec de la préparation de l'image pour le presse-papiers.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="931"/>
    <source>Result copied to the clipboard.</source>
    <translation>Résultat copié dans le presse-papier.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="950"/>
    <source>Failed to encode PNG for clipboard.</source>
    <translation>Échec de l'encodage du PNG pour le presse-papier.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="957"/>
    <source>Transparent PNG copied to clipboard.</source>
    <translation>PNG transparent copié dans le presse-papier.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="980"/>
    <source>Could not write the temporary file:
</source>
    <translation>Impossible d'écrire le fichier temporaire :
</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1042"/>
    <source>⬆ &lt;a href="%1" style="color:#102217;"&gt;New version %2 available — click to open releases&lt;/a&gt;</source>
    <translation>⬆ &lt;a href="%1" style="color:#102217;"&gt;Nouvelle version %2 disponible — cliquez pour ouvrir les versions&lt;/a&gt;</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1085"/>
    <source>Cancel processing</source>
    <translation>Annuler le traitement</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1087"/>
    <source>Cancels the current operation</source>
    <translation>Annule l'opération en cours</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1171"/>
    <source>U²-Netp — fast (~5 MB)</source>
    <translation>U²-Netp — rapide (~5 Mo)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1173"/>
    <source>U²-Net  — quality (~176 MB)</source>
    <translation>U²-Net — qualité (~176 Mo)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1200"/>
    <source>Custom path</source>
    <translation>Chemin personnalisé</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1223"/>
    <source>Finishing processing before closing...</source>
    <translation>Fin du traitement avant la fermeture...</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1303"/>
    <source>Multiple items dropped; opening the first.</source>
    <translation>Éléments multiples déposés ; ouverture du premier.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1312"/>
    <source>Batch folder: </source>
    <translation>Dossier du lot : </translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1345"/>
    <source>Picked color: </source>
    <translation>Couleur prélevée : </translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1449"/>
    <source>Pasted from clipboard</source>
    <translation>Collée depuis le presse-papier</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1457"/>
    <source>Image pasted from clipboard.</source>
    <translation>Image collée depuis le presse-papier.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1473"/>
    <source>Clipboard</source>
    <translation>Presse-papier</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1474"/>
    <source>No image found in the clipboard.</source>
    <translation>Aucune image trouvée dans le presse-papier.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1501"/>
    <source>No empty border to crop.</source>
    <translation>Aucune bordure vide à recadrer.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1511"/>
    <source>Auto-crop applied</source>
    <translation>Recadrage automatique appliqué</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1598"/>
    <source>Target color to remove (%1)</source>
    <translation>Couleur d'arrière-plan supprimée (%1)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1618"/>
    <source>Sticker outline color (%1)</source>
    <translation>Couleur du contour de sticker (%1)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1625"/>
    <source>Choose outline color</source>
    <translation>Choisir la couleur du contour</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1646"/>
    <source>Choose background color to remove</source>
    <translation>Choisir la couleur d'arrière-plan à supprimer</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1658"/>
    <source>Corner color detected: </source>
    <translation>Couleur détectée dans les coins : </translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1732"/>
    <source>Color removal completed</source>
    <translation>Suppression par couleur terminée</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1733"/>
    <source>Color</source>
    <translation>Couleur</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1735"/>
    <source>Tolerance</source>
    <translation>Tolérance</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1738"/>
    <source>Color removal failed.</source>
    <translation>Échec de la suppression par couleur.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1801"/>
    <source>Discard the removal and revert to the original image</source>
    <translation>Abandonne la suppression et revient à l'image d'origine</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1802"/>
    <source>Revert to original image</source>
    <translation>Revenir à l'image d'origine</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1806"/>
    <source>Mirror horizontal</source>
    <translation>Retourner horizontalement</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1809"/>
    <source>Mirror vertical</source>
    <translation>Retourner verticalement</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1814"/>
    <source>Pick</source>
    <translation>Prélever</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1818"/>
    <source>Pick target color from the original image</source>
    <translation>Prélever la couleur cible depuis l'image d'origine</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1820"/>
    <source>Pick target color from image</source>
    <translation>Prélever la couleur cible depuis l'image</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1833"/>
    <source>Click the original image to pick the color to remove.</source>
    <translation>Cliquez sur l'image d'origine pour choisir la couleur à supprimer.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1837"/>
    <source>Custom</source>
    <translation>Personnalisé</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1838"/>
    <source>Standard (Transparent)</source>
    <translation>Standard (Transparent)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1839"/>
    <source>E-commerce (White + Shadow)</source>
    <translation>E-commerce (Blanc + Ombre)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1840"/>
    <source>Sticker (White Outline)</source>
    <translation>Sticker (contour blanc)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1841"/>
    <source>Portrait (Blurred Background)</source>
    <translation>Portrait (arrière-plan flou)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1844"/>
    <source>Transparent</source>
    <translation>Transparent</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1846"/>
    <source>White</source>
    <translation>Blanc</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1848"/>
    <source>Black</source>
    <translation>Noir</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1849"/>
    <source>Custom...</source>
    <translation>Personnalisé...</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1850"/>
    <source>Original blur (Portrait)</source>
    <translation>Flou original (Portrait)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1851"/>
    <source>Background image...</source>
    <translation>Image d'arrière-plan...</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1855"/>
    <source>Restore</source>
    <translation>Restaurer</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1856"/>
    <source>Erase</source>
    <translation>Effacer</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1867"/>
    <source>Edge refinement intensity</source>
    <translation>Intensité de l'affinement des bords</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1874"/>
    <source>Sticker outline color</source>
    <translation>Couleur du contour de sticker</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1893"/>
    <source>JPEG and WebP quality</source>
    <translation>Qualité JPEG et WebP</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1896"/>
    <source>PNG compression level (0 none, 9 maximum)</source>
    <translation>Niveau de compression PNG (0 aucune, 9 maximale)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1898"/>
    <source>Copy EXIF, GPS and text metadata to JPEG and PNG</source>
    <translation>Copie les métadonnées EXIF, GPS et texte vers JPEG et PNG</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1902"/>
    <source>Original</source>
    <translation>Original</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1906"/>
    <source>0°</source>
    <translation>0°</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1907"/>
    <source>90°</source>
    <translation>90°</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1908"/>
    <source>180°</source>
    <translation>180°</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1909"/>
    <source>270°</source>
    <translation>270°</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1915"/>
    <source>Removes background color from semi-transparent edges</source>
    <translation>Supprime la couleur d'arrière-plan des bords semi-transparents</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1929"/>
    <source>Crops transparent empty space around the object</source>
    <translation>Recadre l'espace vide transparent autour de l'objet</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1930"/>
    <source>Click and drag to drop the PNG into Photoshop, Telegram or folder</source>
    <translation>Cliquez et faites glisser pour déposer le PNG dans Photoshop, Telegram ou un dossier</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1939"/>
    <source>Processing log...</source>
    <translation>Journal de traitement...</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1975"/>
    <source>Processing progress</source>
    <translation>Progression du traitement</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1977"/>
    <source>Processing...</source>
    <translation>Traitement...</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1993"/>
    <source>Result (editable mask)</source>
    <translation>Résultat (masque modifiable)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1995"/>
    <source>Click to restore or erase areas of the mask.</source>
    <translation>Cliquez pour restaurer ou effacer des zones du masque.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="1999"/>
    <source>Brush mode</source>
    <translation>Mode pinceau</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2000"/>
    <source>Brush radius</source>
    <translation>Rayon du pinceau</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2002"/>
    <source>Undo (Ctrl+Z)</source>
    <translation>Annuler (Ctrl+Z)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2004"/>
    <source>Redo (Ctrl+Y)</source>
    <translation>Rétablir (Ctrl+Y)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2009"/>
    <source>Copy result</source>
    <translation>Copier le résultat</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2011"/>
    <source>Copy transparent PNG</source>
    <translation>Copier le PNG transparent</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2013"/>
    <source>Browse model...</source>
    <translation>Parcourir les modèles...</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2015"/>
    <source>Auto-crop</source>
    <translation>Recadrage auto</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2020"/>
    <source>Target color to remove</source>
    <translation>Couleur d'arrière-plan supprimée</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2024"/>
    <source>Removal method</source>
    <translation>Méthode de suppression</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2026"/>
    <source>Color tolerance</source>
    <translation>Tolérance de couleur</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2028"/>
    <source>Background on save</source>
    <translation>Arrière-plan à l'enregistrement</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2029"/>
    <source>Preset</source>
    <translation>Préréglage</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2030"/>
    <source>Format</source>
    <translation>Format</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2032"/>
    <source>Choose between AI (neural network) or Color/Chroma Key (Pixel Art)</source>
    <translation>Choisissez entre IA (réseau neuronal) ou Couleur/Chroma Key (Pixel Art)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2062"/>
    <source>Language</source>
    <translation>Langue</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2078"/>
    <source>Language (applies after restarting the app)</source>
    <translation>Langue (appliquée après le redémarrage de l'application)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2083"/>
    <source>Theme</source>
    <translation>Thème</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2084"/>
    <source>System theme</source>
    <translation>Thème système</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2085"/>
    <source>Light theme</source>
    <translation>Thème clair</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2086"/>
    <source>Dark theme</source>
    <translation>Thème sombre</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2087"/>
    <source>Midnight theme</source>
    <translation>Thème minuit</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2088"/>
    <source>Ocean theme</source>
    <translation>Thème océan</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2089"/>
    <source>Sand theme</source>
    <translation>Thème sable</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2090"/>
    <source>High contrast theme</source>
    <translation>Thème à contraste élevé</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2091"/>
    <source>Application color theme</source>
    <translation>Thème de couleur de l'application</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2096"/>
    <source>Execution provider</source>
    <translation>Fournisseur d'exécution</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2097"/>
    <source>Provider: Auto</source>
    <translation>Fournisseur : Auto</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2098"/>
    <source>Provider: CPU</source>
    <translation>Fournisseur : CPU</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2099"/>
    <source>Provider: CUDA</source>
    <translation>Fournisseur : CUDA</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2100"/>
    <source>Provider: DirectML</source>
    <translation>Fournisseur : DirectML</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2101"/>
    <source>Provider: CoreML</source>
    <translation>Fournisseur : CoreML</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2102"/>
    <source>Select the ONNX provider. The change applies to the next model load.</source>
    <translation>Sélectionnez le fournisseur ONNX. Le changement s'applique au prochain chargement du modèle.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2109"/>
    <source>Preferences</source>
    <translation>Préférences</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2112"/>
    <source>Appearance, language and AI runtime</source>
    <translation>Apparence, langue et exécution IA</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2125"/>
    <source>The language will be applied after restarting Aletheia.</source>
    <translation>La langue sera appliquée après le redémarrage d'Aletheia.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2152"/>
    <source>Result</source>
    <translation>Résultat</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2191"/>
    <source>Compare</source>
    <translation>Comparer</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2194"/>
    <source>Compare before and after</source>
    <translation>Comparer l'avant et l'après</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2197"/>
    <source>Drag the divider to see before/after (disables the brush)</source>
    <translation>Faites glisser le séparateur pour voir l'avant/après (désactive le pinceau)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2203"/>
    <source>Before/after comparison enabled.</source>
    <translation>Comparaison avant/après activée.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2204"/>
    <source>Comparison disabled.</source>
    <translation>Comparaison désactivée.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2207"/>
    <source>Inspector</source>
    <translation>Inspecteur</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2211"/>
    <source>Show / hide inspector panel</source>
    <translation>Afficher / masquer le panneau inspecteur</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2212"/>
    <source>Toggle inspector panel</source>
    <translation>Afficher/masquer le panneau inspecteur</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2217"/>
    <source>Zoom out</source>
    <translation>Zoom arrière</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2218"/>
    <source>Zoom out result (Ctrl + mouse wheel)</source>
    <translation>Zoom arrière du résultat (Ctrl + molette)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2221"/>
    <source>Zoom in</source>
    <translation>Zoom avant</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2222"/>
    <source>Zoom in result (Ctrl + mouse wheel)</source>
    <translation>Zoom avant du résultat (Ctrl + molette)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2224"/>
    <source>Fit</source>
    <translation>Ajuster</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2227"/>
    <source>Fit result to the workspace (Ctrl+0)</source>
    <translation>Ajuster le résultat à l'espace de travail (Ctrl+0)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2228"/>
    <source>1:1</source>
    <translation>1:1</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2230"/>
    <source>Zoom actual pixels (Ctrl+1)</source>
    <translation>Zoom pixels réels (Ctrl+1)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2231"/>
    <source>Zoom actual pixels (1:1)</source>
    <translation>Zoom pixels réels (1:1)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2238"/>
    <source>View</source>
    <translation>Affichage</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2241"/>
    <source>Rendering and pixel grid options</source>
    <translation>Options de rendu et grille de pixels</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2243"/>
    <source>Pixelated</source>
    <translation>Pixellisé</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2247"/>
    <source>Pixelated (no smoothing) vs smooth scaling</source>
    <translation>Pixellisé (sans lissage) vs mise à l'échelle lissée</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2248"/>
    <source>Grid</source>
    <translation>Grille</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2251"/>
    <source>Pixel grid at high zoom</source>
    <translation>Grille de pixels à fort zoom</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2267"/>
    <source>Latest status message</source>
    <translation>Dernier message d'état</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2276"/>
    <source>Copy result to clipboard (Ctrl+C or Ctrl+Shift+C)</source>
    <translation>Copier le résultat dans le presse-papier (Ctrl+C ou Ctrl+Maj+C)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2277"/>
    <source>Copy</source>
    <translation>Copier</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2281"/>
    <source>Copy transparent PNG to clipboard</source>
    <translation>Copier le PNG transparent dans le presse-papier</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2284"/>
    <source>Copy PNG</source>
    <translation>Copier le PNG</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2388"/>
    <source>Editor</source>
    <translation>Éditeur</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2432"/>
    <source>Batch finished with errors</source>
    <translation>Lot terminé avec des erreurs</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2433"/>
    <source>Processed: %1 OK, %2 failed.
See the log for details.</source>
    <translation>Traitées : %1 OK, %2 en échec.
Consultez le journal pour plus de détails.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2437"/>
    <source>Batch completed</source>
    <translation>Lot terminé</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2438"/>
    <source>%1 images processed successfully.</source>
    <translation>%1 images traitées avec succès.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2451"/>
    <source>Batch</source>
    <translation>Lot</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2453"/>
    <source>Models</source>
    <translation>Modèles</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2454"/>
    <source>Help</source>
    <translation>Aide</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2481"/>
    <source>Execution provider changed; model will reload.</source>
    <translation>Fournisseur d'exécution modifié ; le modèle sera rechargé.</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2694"/>
    <source>Show alpha mask</source>
    <translation>Afficher le masque alpha</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2697"/>
    <source>Toggle alpha mask visualization (alpha-only)</source>
    <translation>Basculer l'affichage du masque alpha (alpha seul)</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2703"/>
    <source>File</source>
    <translation>Fichier</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2704"/>
    <source>Open...</source>
    <translation>Ouvrir...</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2707"/>
    <source>Open recent</source>
    <translation>Ouvrir récent</translation>
  </message>
  <message>
    <location filename="src/gui/mainwindow.cpp" line="2709"/>
    <source>Quit</source>
    <translation>Quitter</translation>
  </message>
</context>
<context>
  <name>src/gui/maskeditcanvas.cpp</name>
  <message>
    <location filename="src/gui/maskeditcanvas.cpp" line="396"/>
    <source>Click 'Remove background' to generate
a mask and edit it manually</source>
    <translation>Cliquez sur 'Supprimer l'arrière-plan' pour générer
un masque et l'éditer manuellement</translation>
  </message>
</context>
<context>
  <name>src/gui/optionspanel.cpp</name>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="69"/>
    <source>1 · Remove</source>
    <translation>1 · Supprimer</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="77"/>
    <source>AI (Neural network)</source>
    <translation>IA (réseau neuronal)</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="80"/>
    <source>Color / Chroma Key (Pixel Art)</source>
    <translation>Couleur / Chroma Key (Pixel Art)</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="100"/>
    <source>Custom model file</source>
    <translation>Fichier de modèle personnalisé</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="139"/>
    <source>Click to choose the color to be removed</source>
    <translation>Cliquez pour choisir la couleur à supprimer</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="140"/>
    <source>Detects the dominant color in image corners</source>
    <translation>Détecte la couleur dominante dans les coins de l'image</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="144"/>
    <source>Target color</source>
    <translation>Couleur cible</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="153"/>
    <source>0% for exact pixel art; increase for noisy backgrounds</source>
    <translation>0 % pour un pixel art exact ; augmentez pour les fonds bruités</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="155"/>
    <source>Despill</source>
    <translation>Décontamination</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="157"/>
    <source>Feather</source>
    <translation>Adoucissement</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="161"/>
    <source>Unchecked: removes color in entire image (including holes between limbs);
Checked: removes only background connected to the borders.</source>
    <translation>Décoché : supprime la couleur dans toute l'image (y compris entre les membres) ;
Coché : supprime uniquement l'arrière-plan relié aux bords.</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="165"/>
    <source>Keeps edges perfectly sharp without feathering (essential for Pixel Art &amp; Sprites).</source>
    <translation>Garde des bords parfaitement nets sans adoucissement (indispensable pour le Pixel Art et les sprites).</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="180"/>
    <source>2 · Refine</source>
    <translation>2 · Affiner</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="187"/>
    <source>Brush</source>
    <translation>Pinceau</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="199"/>
    <source>After removing the background, use the brush to touch up details, auto-crop or drag the result.</source>
    <translation>Après avoir supprimé l'arrière-plan, utilisez le pinceau pour retoucher les détails, le recadrage auto ou faites glisser le résultat.</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="233"/>
    <source>Intensity</source>
    <translation>Intensité</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="236"/>
    <source>Refinement intensity</source>
    <translation>Intensité de l'affinement</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="248"/>
    <source>Alpha below this value becomes fully transparent</source>
    <translation>L'alpha en dessous de cette valeur devient totalement transparent</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="249"/>
    <source>Threshold</source>
    <translation>Seuil</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="252"/>
    <source>Noise threshold</source>
    <translation>Seuil de bruit</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="260"/>
    <source>Width</source>
    <translation>Épaisseur</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="263"/>
    <source>Outline width</source>
    <translation>Épaisseur du contour</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="278"/>
    <source>Blur</source>
    <translation>Flou</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="281"/>
    <source>Shadow blur</source>
    <translation>Flou de l'ombre</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="284"/>
    <source>Offset</source>
    <translation>Décalage</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="286"/>
    <source>×</source>
    <translation>×</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="290"/>
    <source>Opacity</source>
    <translation>Opacité</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="293"/>
    <source>Shadow opacity</source>
    <translation>Opacité de l'ombre</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="306"/>
    <source>3 · Export</source>
    <translation>3 · Exporter</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="318"/>
    <source>PNG (transparent)</source>
    <translation>PNG (transparent)</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="319"/>
    <source>JPEG</source>
    <translation>JPEG</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="320"/>
    <source>WebP</source>
    <translation>WebP</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="323"/>
    <source>JPEG/WebP quality</source>
    <translation>Qualité JPEG/WebP</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="325"/>
    <source>PNG compression</source>
    <translation>Compression PNG</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="334"/>
    <source>Final size</source>
    <translation>Taille finale</translation>
  </message>
  <message>
    <location filename="src/gui/optionspanel.cpp" line="335"/>
    <source>Rotation</source>
    <translation>Rotation</translation>
  </message>
</context>
<context>
  <name>src/gui/preferencesdialog.cpp</name>
  <message>
    <location filename="src/gui/preferencesdialog.cpp" line="67"/>
    <source>Appearance</source>
    <translation>Apparence</translation>
  </message>
  <message>
    <location filename="src/gui/preferencesdialog.cpp" line="70"/>
    <source>Applied immediately and saved for future sessions.</source>
    <translation>Appliqué immédiatement et enregistré pour les prochaines sessions.</translation>
  </message>
  <message>
    <location filename="src/gui/preferencesdialog.cpp" line="80"/>
    <source>Applied after restarting Aletheia.</source>
    <translation>Appliqué après le redémarrage d'Aletheia.</translation>
  </message>
  <message>
    <location filename="src/gui/preferencesdialog.cpp" line="81"/>
    <source>Language and region</source>
    <translation>Langue et région</translation>
  </message>
  <message>
    <location filename="src/gui/preferencesdialog.cpp" line="90"/>
    <source>Used the next time the AI model is loaded.</source>
    <translation>Utilisé la prochaine fois que le modèle d'IA est chargé.</translation>
  </message>
  <message>
    <location filename="src/gui/preferencesdialog.cpp" line="91"/>
    <source>AI runtime</source>
    <translation>Exécution IA</translation>
  </message>
  <message>
    <location filename="src/gui/preferencesdialog.cpp" line="95"/>
    <source>Close</source>
    <translation>Fermer</translation>
  </message>
</context>
</TS>
