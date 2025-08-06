#-----------------------------------------
# Code MIPS généré par le compilateur COREC (2-pass)
#-----------------------------------------

.data
var_0: .word 0
str_1: .asciiz "Entrez une valeur entière NR : "
newline: .asciiz "\n"

.text
.globl main

main:
   # === Seconde passe: instructions ===

# -- PROGRAM: doitgen --
# -- MAIN --
   # printstr: "Entrez une valeur entière NR : "
   la  $a0, str_1
   li  $v0, 4   # print_string
   syscall
   # read(NR)
   li $v0, 5    # code syscall read_int
   syscall
   move $t0, $v0
   la $t1, var_0
   sw $t0, 0($t1)
   # print(NR)
   lw $a0, var_0
   li $v0, 1
   syscall
   la  $a0, newline
   li  $v0, 4
   syscall
# -- FIN MAIN --

# -- FIN PROGRAM: doitgen --


   # Sortie du programme
   li $v0, 10   # code syscall pour exit
   syscall
