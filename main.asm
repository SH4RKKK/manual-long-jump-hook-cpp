.data
ReturnAddress dq 0 ;return address here
packet_id dq 0 ;sniffer variable

.code
CodeCave proc
        db  0                   ;trampoline bytes
        mov [packet_id],rax     ;mov instruction here to fill packet_id
        jmp ReturnAddress
CodeCave endp

MoveData proc
        mov rax, [packet_id]    
        mov [rcx], rax
        ret
MoveData endp
end