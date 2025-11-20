#!/bin/bash
# Test 3: Crear procesos que generen subprocesos y mostrar el árbol

./procman << EOF
create bash -c "sleep 10 & sleep 20 & wait"
tree
quit
EOF
