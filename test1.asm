    LDA #$00        ; First Fibonacci number
    STA $0300       ; Store at 0x0300
    LDA #$01        ; Second Fibonacci number
    STA $0301       ; Store at 0x0301
    
    LDX #$02        ; Counter starts at 2
fib_loop:
    CLC             ; Clear carry
    LDA $02FE,X     ; Load F(n-2)
    ADC $02FF,X     ; Add F(n-1)
    STA $0300,X     ; Store F(n)
    INX             ; Increment counter
    CPX #$0A        ; Check if we've done 10 numbers
    BNE fib_loop    ; Continue if not
    
    LDA $0309       ; Load 10th Fibonacci number
    LDX #$03        ; System call ID = 3 (puthex8)
    BRK             ; Print result and exit