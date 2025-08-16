# Projet Réseau 2023

## Membres
 - CHERIF Baptiste

## Usage
  - Lancement des VMs en mode SSH 
  
    ```bash
    $ vagrant up
    $ vagrant ssh
    ```  
    
  - Le tunnel entre VM1-6 et VM3-6 se déploie automatiquement au lancement des VMs
  - Pour lancer le tunnel de façon manuelle, il faut exécuter le programme tunnel46d.c :  
  
    ```bash
    VM1-6$ sudo /mnt/partage/tunnel46d
    VM3-6$ sudo /mnt/partage/tunnel46d
    ```
  - Afin de lancer wireshark en mode graphique, il faut utiliser l'alias suivant :  
  
    ```bash
    $ xshark
    ```