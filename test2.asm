; Store "HELLO" at $0400
        LDA #$48        ; 'H'
        STA $0400
        LDA #$45        ; 'E'
        STA $0401
        LDA #$4C        ; 'L'
        STA $0402
        LDA #$4C        ; 'L'
        STA $0403
        LDA #$4F        ; 'O'
        STA $0404
        LDA #$00        ; Null terminator
        STA $0405

        ; Initialize indices
        LDX #$00        ; Start index = 0
        LDY #$04        ; End index = 4

reverse_loop:
        STY $10         ; Save Y temporarily
        CPX $10         ; Compare X with Y
        BCS reverse_done; If X >= Y, we're done

        ; Swap characters
        LDA $0400,X
        PHA
        LDA $0400,Y
        STA $0400,X
        PLA
        STA $0400,Y

        INX
        DEY
        JMP reverse_loop

reverse_done:
        ; Print reversed string
        LDA #$00
        STA $00
        LDA #$04
        STA $01
        LDX #$02        ; Syscall: print string
        BRK

        ; Exit properly
        LDA #$00        ; Exit code = 0
        LDX #$00        ; Syscall: exit
        BRK