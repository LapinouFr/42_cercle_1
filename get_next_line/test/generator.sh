#!/bin/bash

# Vérification des paramètres
if [ -z "$1" ]; then
  echo "Usage: $0 <nombre_de_fichiers>"
  exit 1
fi

# Nombre de fichiers à créer
n=$1

# Dossier de destination
output_dir="./testfiles"

# Création du dossier s'il n'existe pas
rm -rf "$output_dir"
mkdir -p "$output_dir"



for i in $(seq 1 2); do
  empty_file_name=$(printf "fichier_%04d.txt" "$i")
  touch "$output_dir/$empty_file_name"
done

for i in $(seq 3 4); do
  char_file_name=$(printf "fichier_%04d.txt" "$i")
  touch "$output_dir/$char_file_name"
  echo -n "o" >> "$output_dir/$char_file_name"
done

for i in $(seq 5 6); do
  char_file_name=$(printf "fichier_%04d.txt" "$i")
  touch "$output_dir/$char_file_name"
  echo -n -e "\n" >> "$output_dir/$char_file_name"
done

i=$((i+1))
file_name=$(printf "fichier_%04d.txt" "$i")
touch "$output_dir/$file_name"
echo -n -e "Bla bla bla sans new line" > "$output_dir/$file_name"

i=$((i+1))
file_name=$(printf "fichier_%04d.txt" "$i")
touch "$output_dir/$file_name"
echo -n -e "Des new lines consecutifs\n\n\nahhahhh\n\n\n" > "$output_dir/$file_name"
i=$((i+1))


n=$((n+i))
# Générer n fichiers avec des lignes aléatoires
for i in $(seq $i $n); do
  file_name=$(printf "fichier_%04d.txt" "$i")
  line_count=$((RANDOM % 9 + 3)) # Nombre de lignes aléatoires entre 5 et 10
  
  for j in $(seq 1 $line_count); do
    echo "Lecture $file_name ligne $j." >> "$output_dir/$file_name"
  done
done



# Ajouter un fichier avec des caractères spéciaux
special_file="fichier_special.txt"
echo -e "Ligne avec !@#\nLigne avec \$%^&*\nLigne avec (){}[]" > "$output_dir/$special_file"

# Ajouter le fichier lorem ipsum se terminant avec un \n
lorem_file="fichier_lorem_avec_nl.txt"
cat <<EOL > "$output_dir/$lorem_file"
Lorem ipsum dolor sit amet, consectetur adipiscing elit.
Sed do eiusmod tempor incididunt ut labore et dolore magna aliqua.
Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat.
EOL

# Ajouter le fichier lorem ipsum sans \n final
lorem_file_no_nl="fichier_lorem_sans_nl.txt"
printf "Lorem ipsum dolor\nsit amet, \nconsectetur\nadipiscing elit." > "$output_dir/$lorem_file_no_nl"

