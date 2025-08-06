#-----------------------------------------
# Code MIPS généré par le compilateur COREC (2-pass)
#-----------------------------------------

.data
var_0: .word 0
var_1: .word 0
var_2: .word 0
var_3: .word 0
var_4: .word 0
str_5: .asciiz "Entrez une valeur entière NR : "
str_6: .asciiz "Entrez une valeur entière NQ : "
str_7: .asciiz "Entrez une valeur entière NP : "
str_8: .asciiz "Le résultat est : "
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


Initc4:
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


Eq1:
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


Eq2:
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
   # printstr: "Entrez une valeur entière NR : "
   la  $a0, str_5
   li  $v0, 4   # print_string
   syscall
   # read(NR)
   li $v0, 5    # code syscall read_int
   syscall
   move $t0, $v0
   la $t1, var_2
   sw $t0, 0($t1)
   # printstr: "Entrez une valeur entière NQ : "
   la  $a0, str_6
   li  $v0, 4   # print_string
   syscall
   # read(NQ)
   li $v0, 5    # code syscall read_int
   syscall
   move $t0, $v0
   la $t1, var_3
   sw $t0, 0($t1)
   # printstr: "Entrez une valeur entière NP : "
   la  $a0, str_7
   li  $v0, 4   # print_string
   syscall
   # read(NP)
   li $v0, 5    # code syscall read_int
   syscall
   move $t0, $v0
   la $t1, var_4
   sw $t0, 0($t1)
   # printstr: "Le résultat est : "
   la  $a0, str_8
   li  $v0, 4   # print_string
   syscall
   # print(???)
# -- FIN MAIN --

# -- FIN PROGRAM: doitgen --


   # Sortie du programme
   li $v0, 10   # code syscall pour exit
   syscall
