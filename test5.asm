; Initialize array with values at 0x0500
    LDA #$06        ; Array size
    STA $0500
    LDA #$12
    STA $0501
    LDA #$7D
    STA $0502
    LDA #$2A
    STA $0503
    LDA #$FF        ; Maximum value (255)
    STA $0504
    LDA #$45
    STA $0505
    LDA #$89
    STA $0506

    ; Initialize max with first element
    LDA $0501       ; Load first array element
    STA $0510       ; Store as current max

    LDX #$02        ; Start from second element (index 2)

find_max_loop:
    LDA $04FF,X     ; Load current element
    CMP $0510       ; Compare with current max
    BCC not_greater ; If current < max, skip
    BEQ not_greater ; If current = max, skip

    ; Current element is greater, update max
    STA $0510

not_greater:
    INX             ; Move to next element
    CPX #$07        ; Check if we've processed all elements
    BNE find_max_loop

    ; Print the maximum value found
    LDA $0510       ; Load max value
    LDX #$03        ; System call ID = 3 (puthex8)
    BRK             ; Print result

    ; Exit properly
    LDA #$00        ; Exit code = 0
    LDX #$00        ; System call ID = 0 (exit)
    BRK             ; Exit program