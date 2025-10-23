
#!/bin/bash

echo "BUILD ..."
make 

echo -e "\nEXEC codigo original ..." 
./lab3

echo -e "\nEXEC codigo optimizado ... "
./lab3_opt

echo -e "\nSe generaron dos archivos log. Correspondiente al codigo original y al optimizado ...\n"
ls -l | grep log

echo -e "\nComparacion de salida entre files ..."

diff_result="$(diff log.txt log_opt.txt)"
exit_code="$?"

if [[ "${exit_code}" -eq 0 ]]; then
    echo -e "The test is successful\n"
else
    echo "Diferencias entre resultados: "
    echo "${diff_result}" | less -R
    echo "Diferencias entre resultados: "
fi

make clean