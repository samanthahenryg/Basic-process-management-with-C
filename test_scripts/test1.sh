#!/bin/bash
# Test 1: Crear un proceso simple y esperar a que termine

./procman << EOF
create sleep 5
list
wait
quit
EOF
