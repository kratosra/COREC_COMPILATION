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

# -- PROGRAM: doitgen --

Inita:
   # Prologue
   addi $sp, $sp, -8
   sw   $ra, 4($sp)
   sw   $fp, 0($sp)
   move $fp, $sp
   # Épilogue
   move $sp, $fp
   lw   $fp, 0($sp)
   lw   $ra, 4($sp)
   addi $sp, $sp, 8
   jr $ra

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

# -- FIN PROGRAM: doitgen --


   # Sortie du programme
   li $v0, 10   # code syscall pour exit
   syscall
