uint64_t _NSString_HTTPHeader_isSubscribeURL(uint64_t x0) {
    bool v3;
    uint32_t v2;
    if (objc_msgSend_length() < 9) return 0; 
    objc_msgSend_getCharacters_range(x0  ); 
    if (*(uint16_t*)(sp - 0x2c) != 0x2f) return 0;
    uint32_t v1 = *(uint16_t*)(sp - 0x30);
    if (v1 == 0x73) {
        if ((*(uint16_t*)(sp - 0x38) & 0xffffffdf) != 0x48 || (*(uint16_t*)(sp - 0x36) & 0xffffffdf) != 0x54 || (*(uint16_t*)(sp - 0x34) & 0xffffffdf) != 0x54 || (*(uint16_t*)(sp - 0x32) & 0xffffffdf) != 0x50 || *(uint16_t*)(sp - 0x2e) != 0x3a) return 0;
        v2 = *(uint16_t*)(sp - 0x2a);
    } else {
        if (v1 == 0x53) {
            if ((*(uint16_t*)(sp - 0x38) & 0xffffffdf) != 0x48 || (*(uint16_t*)(sp - 0x36) & 0xffffffdf) != 0x54 || (*(uint16_t*)(sp - 0x34) & 0xffffffdf) != 0x54 || (*(uint16_t*)(sp - 0x32) & 0xffffffdf) != 0x50 || *(uint16_t*)(sp - 0x2e) != 0x3a) {
                v3 = 0;
            } else {
                v2 = *(uint16_t*)(sp - 0x2a);
                v3 = v2 == 0x2f;
            }
            return v3;
        }
        if (v1 != 0x3a || (*(uint16_t*)(sp - 0x38) & 0xffffffdf) != 0x48 || (*(uint16_t*)(sp - 0x36) & 0xffffffdf) != 0x54 || (*(uint16_t*)(sp - 0x34) & 0xffffffdf) != 0x54 || (*(uint16_t*)(sp - 0x32) & 0xffffffdf) != 0x50) return 0;
        v2 = *(uint16_t*)(sp - 0x2e);
    }
    return v2 == 0x2f;
}
