# Laboratorio 3 - Optimización
### SOII - FCEFyN - UNC - 2023


## Introduccion:

Intuitivamente podemos decir que un software eficiente (high performance) es uno que se ejecuta más rápido que uno no eficiente, pero esto no es suficiente, porque puede que sea más rápido, pero que ambos sean no eficientes.
Hay que entender que eficiencia no es lo mismo que performance, pero están relacionadas. Eficiencia se refiere al uso óptimo de los recursos y el desperdicio de los mismos. Un programa eficiente realiza un buen uso de los recursos de hardware, ni realiza tareas que no tiene que hacer.

Por otro lado, la performance siempre se refiere a métricas. La métrica más común es la velocidad, es decir, cuán rápido es el software. Se puede utilizar la variable tiempo para medir esta métrica, pero no es la única (clocks, instrucciones, etc.).

Para este laboratorio se dispone de un programa en lenguaje C llamado laboratorio3.c. Se buscará realizar una optimización del código base para obtener una mejor performance.


## HARDWARE

El hardware utilizado para la ejecución de este programa es la siguiente:

![HW](img/HW.png)

## Desarrollo

##### Primera Ejecución:

La primera ejecución es sobre el archivo original base. El mismo se compila sin los flags de gcc y utilizando el comando time para verificar el tiempo de ejecución. Luego se usó también la herramienta valgrind para analizar y encontrar los errores en el código.

- **time ./lab3**

![time0](img/time0.png)

- **valgrind ./lab3**

![val1](img/val1.png) 


![val3](img/val3.png) 

Muchos errores que analiza y detecta esta herramienta corresponden a los printf en la función  _print()_ .

**Estos errores que se presentan en la función son consecuencia de que la variables del array en los primeros lugares ya que cuando se realiza el compute() los primeros lugares tienen el valor sin inicializar ya que están igualados a la variable “accum” cuando se ejecuta anteriormente la funcion compute() por lo que cuando el ciclo for recorre la matriz en estas posiciones no va tener ningún valor.**

 Estos errores serán los primeros a tener en cuenta para lograr una optimización del código.

Se buscó una herramienta que nos ofrezca mayor detalle a la hora de hacer un analisis del programa de este presente laboratorio. 
Se encontró una herramienta llamada **gprof** para el análisis de rendimiento de código en UNIX que permite crear un profiling del comportamiento dinamico del programa en nuestro hardware. Se utilizara esta herramienta en conjunto con time para llevar un analisis mas detallado.
El objetivo es averiguar el tiempo dedicado a la ejecución de diferentes partes del programa para detectar los puntos problemáticos y las áreas dónde sea posible llevar a cabo una optimización del rendimiento 

- **gprof -b lab3**

![gp0](img/gp0.png) 

Acá podemos verificar el tiempo de ejecución en nuestro código y dedicado a las diferentes funciones que tiene el código. 
- total time %: porcentaje de tiempo de ejecución que pasó en esta funcion y los procesos hijos que ejecute.

- self time %: es el porcentaje de tiempo de ejecución que transcurrió en esta funcion solamente.

- total calls: el total de veces que esta función fue llamada.

El tiempo acumulativo del programa original es de **10,3 s.**

### Cambios:

#### 1) Primer cambio:

El primer cambio surge de agregar los flags de compilación solicitados en GCC.
 _-Wall -pedantic -Werror -Wextra -Wconversion -std=gnu11_
 
Se crea un archivo Makefile para compilar y ejecutar el programa y se evidencian ciertos errores:

![make](img/make.png) 

Luego de corregir estos errores y también modificar los datos definidos como double a **float**. 
A su vez se eliminó la variable i del main que no era utilizada.

Para asegurarnos de que el compilador no intervendrá realizando ninguna optimización, se agrega la flag **-O0**, y para poder realizar análisis con la herramienta gprof se agrega la flag **-pg**

De esta manera se volvió a correr el programa evidenciando pequeños cambios en los tiempos de ejecución. 

- **time ./lab3** 

![time1](img/time1.png)

- **gprof lab3**

![gp1](img/gp1.png) 

El tiempo de ejecucion del programa es de  **8,3 s.**

#### 2) Segundo cambio:

El segundo cambio corresponde a lo mencionado anteriormente. Muchos errores encontrados con la herramienta valgrind son sobre la funcion print(). Por lo que se decidio añadir un archivo log.txt para reemplazar los printf de esta funcion por fprintf al archivo. 

A su vez se cambió los tipo de datos utilizados en los ciclos for del codigo a unsigned short int  para reducir tanto como se pueda el uso de memoria en estas variables al recorrer la matriz en los ciclos for.

A partir de estos cambios los tiempos de ejecución han mejorado y podemos evidenciarlos.

- **time ./lab3** 

![time2](img/time2.png)

- **gprof lab3**

![gp2](img/gp2.png) 

El tiempo de ejecucion del programa es de  **0,16 s.**


#### 3) Tercer cambio:

El tercer cambio corresponde sobre la función **alloc_matrix**. Esta función en principio aloca la memoria. Lo que se busca es es utilizar calloc() en vez malloc() para asignar la memoria y asignar en 0 todos los bytes. Ya que luego se completará la matriz a partir de la función fill().
Con estos cambios no hay grandes diferencias en los tiempos de ejecución pero se optó por mantener este cambio al código.

- **time ./lab3** 

![time3](img/time3.png)

- **gprof lab3**

![gp3](img/gp3.png) 

El tiempo de ejecucion del programa es de **0,15 s.**

#### 4) Cuarto cambio:

Por último el cambio más importante y significativo con la herramienta gprof  fue modificar la función compute() la cual tenía 3 ciclos for reduciéndolo a 2 ciclos.  El objetivo en compute es el de establecer en ciertos lugares de la matriz unos valores calculados en base a ciertos parámetros.
He decidido por declarar e inicializar dentro de esta función la matriz kern de tipo **__int8_t** y quitarla de main ya que solo se utiliza en esta función dicha matriz.
Se borró la instrucción printf, que no aporta nada y ralentiza muchísimo la función.
Y al quitar el último for y manteniendo la funcionalidad logramos reducir el costo de iteración de este último for y evitar cálculos innecesarios.

Los cambios reducen el último tiempo acumulativo mencionado anteriormente.

- **time ./lab3** 

![val4](img/val4.png) 

- **gprof lab3**

![gp4](img/gp4.png) 

El tiempo de ejecucion del programa es de **0,11 s.**

También para finalizar la optimización se volvió a ejecutar el programa con la herramienta valgrind la cual ahora nos evidencia 0 errores a diferencia de la primera ejecución que se realizo de nuestro programa original. 

- **valgrind ./lab3**

![val2](img/val2.png) 

De esta manera podemos calcular la mejora de ejecución del programa optimizado en base a time o la herramienta gprof. 
#### El tiempo de ejecución se redujo en un total de: 80%  en base al profiling de gprof
#### Podemos ver la reduccion de ejecucion inicial y final con time el cual de 10s paso a 0,21 aproximadamente.

Se realizaron varias ejecuciones e iteracion para evidenciar estos cambios de tiempo a pesar de que solamente vemos en este informe algunas iteraciones realizadas para esta documentacion.


### SCRIPT UNIT TEST

Para hacer una rápida evaluación de la optimización y verificar resultados se encuentra la carpeta _/unit _test_ la cual cuenta con el código fuente original y el código fuente optimizado. Para comprobar que la salida de ambos programas sea la misma, la sede del random y el valor inicial de accum sea el mismo. Por lo que decidí establecer una única semilla en ambos códigos y que la salida sea enviada a un archivo txt en ambos casos. Luego se compara ambos files mediante el comando _diff_ .

```bash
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
```

## Conclusion

El objetivo de este laboratorio es evidenciar  como mejorar la performance ya que este concepto siempre se refiere a métricas. La métrica más común es la velocidad, es decir, cuán rápido es el software. Se puede utilizar la variable tiempo para medir esta métrica como las que vimos en este documento y poder hacer mejoras en nuestro software hacinedolo optimo para ejecutar en el HW del usuario.