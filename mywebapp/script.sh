#!/bin/bash
apt update
apt install apache2 -y
systemctl enable --now apache2
echo "welcome" > /var/www/html/index.html
