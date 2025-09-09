ldi A 10
mov M A 16
ldi A 20
mov M A 17
mov A M 16
mov M A 248
mov A M 17
mov B M 248
add
mov M A 18
mov A M 18
mov M A 248
ldi A 30
mov B M 248
cmp
jne L0
mov A M 18
mov M A 248
ldi A 1
mov B M 248
add
mov M A 18
jmp L1
L0:
L1:
hlt
