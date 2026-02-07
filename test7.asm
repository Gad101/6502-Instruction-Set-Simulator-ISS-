  ; Matrix A at 0x0500
    LDA #$01
    STA $0500       ; A[0][0]
    LDA #$02
    STA $0501       ; A[0][1]
    LDA #$03
    STA $0502       ; A[1][0]
    LDA #$04
    STA $0503       ; A[1][1]
    
    ; Matrix B at 0x0510
    LDA #$05
    STA $0510       ; B[0][0]
    LDA #$06
    STA $0511       ; B[0][1]
    LDA #$07
    STA $0512       ; B[1][0]
    LDA #$08
    STA $0513       ; B[1][1]
    
    ; Result matrix C at 0x0520
    LDX #$00        ; Index counter
matrix_add_loop:
    CLC
    LDA $0500,X     ; Load A[i]
    ADC $0510,X     ; Add B[i]
    STA $0520,X     ; Store in C[i]
    
    INX
    CPX #$04        ; Check if all 4 elements done
    BNE matrix_add_loop
    
    ; Print result C[1][1]
    LDA $0523       ; Load C[1][1] = 4 + 8 = 12
    LDX #$03        ; System call ID = 3 (puthex8)
    BRK
    ; ALWAYS end with exit syscall
    LDA #$00        ; Exit code
    LDX #$00        ; Syscall 0 = exit
    BRK