; Sorted array at 0x0400
    LDA #$02
    STA $0400
    LDA #$05
    STA $0401
    LDA #$08
    STA $0402
    LDA #$0C
    STA $0403
    LDA #$15
    STA $0404
    LDA #$1A
    STA $0405
    LDA #$23
    STA $0406
    LDA #$2F
    STA $0407
    
    LDA #$1A        ; Search for 0x1A
    STA $0410       ; Target value
    
    LDA #$00        ; Left = 0
    STA $0411
    LDA #$07        ; Right = 7
    STA $0412
    
binary_search:
    LDA $0411       ; Load left
    CMP $0412       ; Compare with right
    BEQ check_last  ; If left == right, check last element
    BCS not_found   ; If left > right, not found
    
    ; Calculate mid = (left + right) / 2
    CLC
    ADC $0412       ; A = left + right
    LSR A           ; Divide by 2
    STA $0413       ; Store mid
    TAX             ; X = mid
    
    ; Compare target with array[mid]
    LDA $0410       ; Load target
    CMP $0400,X     ; Compare with array[mid]
    BEQ found       ; If equal, found
    BCC search_left ; If target < array[mid], search left
    
    ; Search right half
    LDA $0413
    CLC
    ADC #$01
    STA $0411       ; left = mid + 1
    JMP binary_search
    
search_left:
    LDA $0413
    SEC
    SBC #$01
    STA $0412       ; right = mid - 1
    JMP binary_search
    
check_last:
    LDX $0411       ; X = left
    LDA $0410       ; Load target
    CMP $0400,X     ; Compare with array[left]
    BEQ found
    
not_found:
    LDA #$FF        ; Return -1 (not found)
    STA $0420
    JMP search_done
    
found:
    LDA $0413       ; Return index
    STA $0420
    
search_done:
    LDA $0420
    LDX #$03        ; System call ID = 3 (puthex8)
    BRK
