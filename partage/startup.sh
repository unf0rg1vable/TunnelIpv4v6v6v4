#!/bin/bash

sudo ansible-playbook -c local -v /vagrant/config.yml

sudo echo "alias xshark='sudo xauth add \$(xauth list \$DISPLAY) && sudo wireshark'" >> /home/vagrant/.bashrc
