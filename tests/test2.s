#-----------------------------------------
# Code MIPS généré par le compilateur COREC (2-pass)
#-----------------------------------------

.data
var_0: .word 0
var_1: .word 0
var_2: .word 0
str_3: .asciiz "Entrez une valeur entière NR : "
str_4: .asciiz "Entrez une valeur entière NQ : "
str_5: .asciiz "Entrez une valeur entière NP : "
str_6: .asciiz "Le résultat est : "
newline: .asciiz "\n"

.text
.globl main

main:
   # === Seconde passe: instructions ===

# -- PROGRAM: Calculatrice --
# -- MAIN --
   # printstr: "Entrez une valeur entière NR : "
   la  $a0, str_3
   li  $v0, 4   # print_string
   syscall
   # read(NR)
   li $v0, 5    # code syscall read_int
   syscall
   move $t0, $v0
   la $t1, var_0
   sw $t0, 0($t1)
   # printstr: "Entrez une valeur entière NQ : "
   la  $a0, str_4
   li  $v0, 4   # print_string
   syscall
   # read(NQ)
   li $v0, 5    # code syscall read_int
   syscall
   move $t0, $v0
   la $t1, var_1
   sw $t0, 0($t1)
   # printstr: "Entrez une valeur entière NP : "
   la  $a0, str_5
   li  $v0, 4   # print_string
   syscall
   # read(NP)
   li $v0, 5    # code syscall read_int
   syscall
   move $t0, $v0
   la $t1, var_2
   sw $t0, 0($t1)
   # printstr: "Le résultat est : "
   la  $a0, str_6
   li  $v0, 4   # print_string
   syscall
   # print(NR)
   lw $a0, var_0
   li $v0, 1
   syscall
   la  $a0, newline
   li  $v0, 4
   syscall
# -- FIN MAIN --

# -- FIN PROGRAM: Calculatrice --


   # Sortie du programme
   li $v0, 10   # code syscall pour exit
   syscall
