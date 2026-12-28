uint64_t _Base64Codec_dataFromBase64String(uint64_t x0, uint64_t x1, uint64_t x2) {
    extern uint64_t global;
    uint64_t v7, v10, v11;
    uint64_t v1 = objc_retain(x2) ;
    uint64_t v2 = objc_retainAutoreleasedReturnValue(objc_msgSend_stringByReplacingOccurrencesOfString_withString(v1  )) ; 
    objc_release(v1) ;
    uint64_t v3 = objc_retainAutoreleasedReturnValue(objc_msgSend_dataUsingEncoding(v2  )) ; 
    uint64_t v4 = objc_retainAutorelease(v3) ;
    uint64_t v5 = objc_msgSend_bytes(v4  ); 
    uint64_t v6 = objc_msgSend_length(v3  ); 
    if (v6 + 4 < v6) {
        objc_release(v3) ;
        v7 = 0;
    } else {
        uint64_t v8 = (v6 + 3) >> 2;
        uint64_t v9 = malloc((v8 << 1) + v8);
        if (v9 == 0) {
            v7 = 0;
        } else {
            if (v6 != 0) {
                v10 = 0;
                v11 = 0;
                while (true) {
                    uint64_t v12 = *(uint8_t*)v5;
                    v5 = v5 + 1;
                    uint8_t v13 = *(uint8_t*)(v12 + 0);
                    if (v13 != 0xff) {
                        *(uint8_t*)(sp - 0x44 + v11) = v13;
                        if (v11 != 3) {
                            v11 = v11 + 1;
                        } else {
                            uint32_t v14 = *(uint8_t*)(sp - 0x43);
                            uint8_t *v15 = (uint8_t *)(v9 + v10);
                            *v15 = (v14 >> 4) | ((uint32_t)*(uint8_t*)(sp - 0x44) << 2);
                            uint32_t v16 = *(uint8_t*)(sp - 0x42);
                            v15[1] = (v16 >> 2) | (v14 << 4);
                            v15[2] = *(uint8_t*)(sp - 0x41) | (v16 << 6);
                            v10 = v10 + 3;
                            v11 = 0;
                        }
                    }
                    if (v6 == 1) break;
                    v6 = v6 - 1;
                }
                if (v11 == 2) {
                    *(uint8_t*)(v9 + v10) = ((uint32_t)*(uint8_t*)(sp - 0x43) >> 4) | ((uint32_t)*(uint8_t*)(sp - 0x44) << 2);
                } else if (v11 == 3) {
                    uint32_t v17 = *(uint8_t*)(sp - 0x43);
                    uint8_t *v18 = (uint8_t *)(v9 + v10);
                    *v18 = (v17 >> 4) | ((uint32_t)*(uint8_t*)(sp - 0x44) << 2);
                    v18[1] = ((uint32_t)*(uint8_t*)(sp - 0x42) >> 2) | (v17 << 4);
                }
            }
            uint64_t v19 = objc_alloc(global /* NSData */) ;
            v7 = objc_msgSend_initWithBytesNoCopy_length_freeWhenDone(v19  ); 
        }
        objc_release(v3) ;
    }
    objc_release(v2) ;
    return objc_autoreleaseReturnValue(v7) ; 
}



void landing_pad(uint64_t x0) {
    objc_end_catch();
    _Unwind_Resume(x0) ;
    __no_fallthrough(); 
}
