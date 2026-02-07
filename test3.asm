    ; Initialize array with unsorted data
    LDA #$08        ; Array size
    STA $0200
    LDA #$25
    STA $0201
    LDA #$12
    STA $0202
    LDA #$7F
    STA $0203
    LDA #$03
    STA $0204
    LDA #$45
    STA $0205
    LDA #$19
    STA $0206
    LDA #$2A
    STA $0207
    LDA #$01
    STA $0208
    
    LDY #$07        ; Outer loop counter (n-1)
outer_loop:
    LDX #$01        ; Inner loop starts at 1
    LDA #$00        ; Swap flag = false
    STA $0210
    
inner_loop:
    LDA $0200,X     ; Load current element
    CMP $01FF,X     ; Compare with previous
    BCS no_swap     ; If current >= previous, no swap
    
    ; Swap elements
    PHA             ; Save current
    LDA $01FF,X     ; Load previous
    STA $0200,X     ; Store at current position
    PLA             ; Restore current
    STA $01FF,X     ; Store at previous position
    
    LDA #$01        ; Set swap flag
    STA $0210
    
no_swap:
    INX             ; Next element
    CPX #$09        ; Check if done with inner loop
    BNE inner_loop
    
    ; Check if any swaps occurred
    LDA $0210
    BEQ sort_done   ; If no swaps, we're done
    
    DEY             ; Decrement outer counter
    BNE outer_loop
    
sort_done:
    LDA $0201       ; Load first sorted element
    LDX #$03        ; System call ID = 3 (puthex8)
    BRK
