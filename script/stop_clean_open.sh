#!/bin/bash

gnome-terminal -- bash -c 'cd ../VM1;
                            vagrant halt; 
                            vagrant destroy -f; 
                            vagrant up;
                            vagrant ssh;
                            exec bash;'

gnome-terminal -- bash -c 'cd ../VM3;
                            vagrant halt; 
                            vagrant destroy -f; 
                            vagrant up;
                            vagrant ssh;
                            exec bash;'

gnome-terminal -- bash -c 'cd ../VM1-6;
                            vagrant halt; 
                            vagrant destroy -f; 
                            vagrant up;
                            vagrant ssh;
                            exec bash;'

gnome-terminal -- bash -c 'cd ../VM2-6;
                            vagrant halt; 
                            vagrant destroy -f; 
                            vagrant up;
                            vagrant ssh;
                            exec bash;'

gnome-terminal -- bash -c 'cd ../VM3-6;
                            vagrant halt; 
                            vagrant destroy -f; 
                            vagrant up;
                            vagrant ssh;
                            exec bash;'
