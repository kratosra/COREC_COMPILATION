#-----------------------------------------
# Code MIPS généré par le compilateur COREC (2-pass)
#-----------------------------------------

.data
var_0: .word 0
var_1: .word 0
var_2: .word 0
newline: .asciiz "\n"

.text
.globl main

main:
   # === Seconde passe: instructions ===

# -- PROGRAM: Calculatrice --
# -- MAIN --
   # print(NP)
   lw $a0, var_2
   li $v0, 1
   syscall
   la  $a0, newline
   li  $v0, 4
   syscall
   # print(NQ)
   lw $a0, var_1
   li $v0, 1
   syscall
   la  $a0, newline
   li  $v0, 4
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
