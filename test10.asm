 ; Store "Value:" string at 0x0400
    LDA #$56        ; 'V'
    STA $0400
    LDA #$61        ; 'a'
    STA $0401
    LDA #$6C        ; 'l'
    STA $0402
    LDA #$75        ; 'u'
    STA $0403
    LDA #$65        ; 'e'
    STA $0404
    LDA #$3A        ; ':'
    STA $0405
    LDA #$20        ; ' '
    STA $0406
    LDA #$00        ; Null terminator
    STA $0407
    
    ; System call 2: puts - Print "Value: "
    LDA #$00        ; Low byte of pointer (0x0400)
    STA $00
    LDA #$04        ; High byte of pointer
    STA $01
    LDX #$02        ; System call ID = 2 (puts)
    BRK
    
    ; System call 3: puthex8 - Print 0x42
    LDA #$42
    LDX #$03        ; System call ID = 3 (puthex8)
    BRK
    
    ; System call 1: putc - Print newline
    LDA #$0A
    LDX #$01        ; System call ID = 1 (putc)
    BRK
    
    ; System call 1: putc - Print '=' three times
    LDA #$3D        ; '='
    LDX #$01
    BRK
    BRK
    BRK
    
    ; System call 1: putc - Print newline
    LDA #$0A
    LDX #$01
    BRK
    
    ; System call 0: exit - Exit with code 5
    LDA #$05        ; Exit code = 5
    LDX #$00        ; System call ID = 0 (exit)
    BRK