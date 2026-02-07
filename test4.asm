   LDA #$17        ; Number to check (23 = prime)
    STA $0300       ; Store number
    
    CMP #$02        ; If number < 2
    BCC not_prime   ; Not prime
    
    LDA #$02        ; Start divisor at 2
    STA $0301
    
check_divisor:
    LDA $0301       ; Load divisor
    CMP $0300       ; Compare with number
    BCS is_prime    ; If divisor >= number, it's prime
    
    ; Divide number by divisor
    LDA $0300       ; Load number
    STA $0302       ; Dividend
    LDA #$00        ; Quotient = 0
    STA $0303
    
divide_loop:
    LDA $0302       ; Load current dividend
    SEC
    SBC $0301       ; Subtract divisor
    BCC check_remainder ; If borrow, done dividing
    STA $0302       ; Store new dividend
    INC $0303       ; Increment quotient
    JMP divide_loop
    
check_remainder:
    LDA $0302       ; Get remainder
    BNE next_divisor ; If remainder != 0, try next divisor
    JMP not_prime   ; If remainder = 0, not prime
    
next_divisor:
    INC $0301       ; Increment divisor
    JMP check_divisor
    
is_prime:
    LDA #$01        ; Result = 1 (is prime)
    STA $0400
    JMP prime_done
    
not_prime:
    LDA #$00        ; Result = 0 (not prime)
    STA $0400
    
prime_done:
    LDA $0400
    LDX #$03        ; System call ID = 3 (puthex8)
    BRK