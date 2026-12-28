uint64_t _NSString_HTTPHeader_isSubscribeChildURL(uint64_t x0) {
    bool v2;
    uint32_t v3;
    if (objc_msgSend_length() < 9) return 0; 
    objc_msgSend_getCharacters_range(x0  ); 
    if (*(uint16_t*)(sp - 0x2c) != 0x2f) return 0;
    uint32_t v1 = *(uint16_t*)(sp - 0x38);
    if (v1 != 0x48) {
        if (v1 == 0x6c) {
            if (*(uint64_t*)(sp - 0x36) != 0x6c00610063006f) return 0;
            if (*(uint16_t*)(sp - 0x2e) != 0x3a) {
                v2 = 0;
            } else {
                v3 = *(uint16_t*)(sp - 0x2a);
                v2 = v3 == 0x2f;
            }
            return v2;
        }
        if (v1 != 0x68) return 0;
    }
    uint32_t v4 = *(uint16_t*)(sp - 0x30);
    if (v4 == 0x73) {
        if ((*(uint16_t*)(sp - 0x36) & 0xffffffdf) != 0x54 || (*(uint16_t*)(sp - 0x34) & 0xffffffdf) != 0x54) return 0;
        if ((*(uint16_t*)(sp - 0x32) & 0xffffffdf) == 0x50) {
            if (*(uint16_t*)(sp - 0x2e) != 0x3a) {
                v2 = 0;
            } else {
                v3 = *(uint16_t*)(sp - 0x2a);
                v2 = v3 == 0x2f;
            }
            return v2;
        }
        return 0;
    }
    if (v4 == 0x53) {
        if ((*(uint16_t*)(sp - 0x36) & 0xffffffdf) != 0x54 || (*(uint16_t*)(sp - 0x34) & 0xffffffdf) != 0x54 || (*(uint16_t*)(sp - 0x32) & 0xffffffdf) != 0x50 || *(uint16_t*)(sp - 0x2e) != 0x3a) {
            v2 = 0;
        } else {
            v3 = *(uint16_t*)(sp - 0x2a);
            v2 = v3 == 0x2f;
        }
        return v2;
    }
    if (v4 != 0x3a || (*(uint16_t*)(sp - 0x36) & 0xffffffdf) != 0x54 || (*(uint16_t*)(sp - 0x34) & 0xffffffdf) != 0x54 || (*(uint16_t*)(sp - 0x32) & 0xffffffdf) != 0x50) return 0;
    v3 = *(uint16_t*)(sp - 0x2e);
    return v3 == 0x2f;
}
