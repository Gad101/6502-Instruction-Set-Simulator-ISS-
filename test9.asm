  ; Store "Hello!" string at 0x0300
    LDA #$48        ; 'H'
    STA $0300
    LDA #$65        ; 'e'
    STA $0301
    LDA #$6C        ; 'l'
    STA $0302
    LDA #$6C        ; 'l'
    STA $0303
    LDA #$6F        ; 'o'
    STA $0304
    LDA #$21        ; '!'
    STA $0305
    LDA #$0A        ; '\n'
    STA $0306
    LDA #$00        ; Null terminator
    STA $0307
    
    ; System call 2: puts - Print "Hello!\n"
    LDA #$00        ; Low byte of pointer (0x0300)
    STA $00
    LDA #$03        ; High byte of pointer
    STA $01
    LDX #$02        ; System call ID = 2 (puts)
    BRK
    
    ; System call 1: putc - Print 'A'
    LDA #$41        ; 'A'
    LDX #$01        ; System call ID = 1 (putc)
    BRK
    
    ; System call 1: putc - Print newline
    LDA #$0A        ; '\n'
    LDX #$01
    BRK
    
    ; System call 3: puthex8 - Print 0xFF
    LDA #$FF
    LDX #$03        ; System call ID = 3 (puthex8)
    BRK
    
    ; System call 1: putc - Print newline
    LDA #$0A
    LDX #$01
    BRK
    
    ; System call 0: exit - Exit with code 0
    LDA #$00        ; Exit code = 0
    LDX #$00        ; System call ID = 0 (exit)
    BRK