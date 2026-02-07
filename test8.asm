    ; Stored password "PASS" at 0x0600
    LDA #$50        ; 'P'
    STA $0600
    LDA #$41        ; 'A'
    STA $0601
    LDA #$53        ; 'S'
    STA $0602
    LDA #$53        ; 'S'
    STA $0603
    LDA #$00        ; Null terminator
    STA $0604
    
    ; Input password "PASS" at 0x0610
    LDA #$50        ; 'P'
    STA $0610
    LDA #$41        ; 'A'
    STA $0611
    LDA #$53        ; 'S'
    STA $0612
    LDA #$53        ; 'S'
    STA $0613
    LDA #$00        ; Null terminator
    STA $0614
    
    LDX #$00        ; Index
password_check_loop:
    LDA $0600,X     ; Load stored char
    CMP $0610,X     ; Compare with input char
    BNE password_fail ; If not equal, fail
    
    CMP #$00        ; Check if end of string
    BEQ password_success
    
    INX
    JMP password_check_loop
    
password_fail:
    LDA #$00        ; Return 0 (failed)
    STA $0620
    JMP password_done
    
password_success:
    LDA #$01        ; Return 1 (success)
    STA $0620
    
password_done:
    LDA $0620
    LDX #$03        ; System call ID = 3 (puthex8)
    BRK
