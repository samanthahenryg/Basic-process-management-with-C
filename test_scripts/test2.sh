#!/bin/bash
# Test 2: Crear un proceso y probar manejo de señales
# Para SIGINT, presionar Ctrl+C manualmente mientras corre el script

./procman << EOF
create sleep 30
list
# Presiona Ctrl+C para probar SIGINT
quit
EOF
