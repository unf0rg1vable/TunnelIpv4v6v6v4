#!/bin/bash

sudo ip addr add 172.16.2.1/24 dev tun0
sudo ip link set dev tun0 up