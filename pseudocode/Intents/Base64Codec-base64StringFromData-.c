uint64_t _Base64Codec_base64StringFromData(uint64_t x0, uint64_t x1, uint64_t x2) {
    extern uint64_t global;
    extern uint64_t global[];
    uint8_t v28;
    uint64_t v3, v12, v13, v14, v15, v16, v17, v18, v25, v26;
    uint8_t *v27;
    uint64_t v1 = objc_retain(x2) ;
    uint64_t v2 = objc_msgSend_length(v1  ); 
    if (v2 > 0xbffffffffffffff9) {
        v3 = 0;
    } else {
        uint64_t v4 = __multiply_high_64(v2, 0xaaaaaaaaaaaaaaab) >> 1;
        uint64_t v5 = (v4 << 1) + v4;
        size_t v6 = global[v2 - v5];
        bool v7 = v2 == v5;
        size_t v8 = (v7 ? v4 : v4 + 1) << 2;
        uint64_t v9 = malloc(v8);
        if (v9 == 0) {
            v3 = 0;
        } else {
            uint64_t v10 = objc_retainAutorelease(v1) ;
            uint64_t v11 = objc_msgSend_bytes(v10  ); 
            if (v2 < 3) {
                v12 = 0;
                v13 = 0;
            } else {
                v14 = v11 + 2;
                v15 = v9 + 3;
                v16 = 0;
                v17 = 0;
                v18 = v2;
                while (true) {
                    uint64_t v19 = *(uint8_t*)(v14 - 2);
                    uint64_t v20 = *(uint8_t*)(v14 - 1);
                    uint64_t v21 = *(uint8_t*)v14;
                    v14 = v14 + 3;
                    *(uint8_t*)(v15 - 3) = *(uint8_t*)((v19 >> 2) + 0);
                    uint8_t v22 = *(uint8_t*)((((v21 >> 6) & 0xffffffffffffffc3) | ((v20 & 0xf) << 2)) + 0);
                    *(uint8_t*)(v15 - 2) = *(uint8_t*)((((v20 >> 4) & 0xffffffffffffffcf) | ((v19 & 3) << 4)) + 0);
                    v18 = v18 - 3;
                    v17 = v17 - 4;
                    uint8_t v23 = *(uint8_t*)((v21 & 0x3f) + 0);
                    *(uint8_t*)(v15 - 1) = v22;
                    *(uint8_t*)v15 = v23;
                    v16 = v16 - 3;
                    if (v18 <= 2) break;
                    v15 = v15 + 4;
                }
                v13 = 0 - v17;
                v12 = 0 - v16;
            }
            uint64_t v24 = v2 - v12;
            if (v24 == 1) {
                v25 = 0;
                v26 = *(uint8_t*)(v11 + v12);
                v27 = (uint8_t *)(v9 + v13);
                v28 = *(uint8_t*)(((((uint32_t)v25 >> 4) & 0xffffffffffffffcf) | ((v26 & 3) << 4)) + 0);
                *v27 = *(uint8_t*)((v26 >> 2) + 0);
                v27[1] = v28;
                v27[2] = *(uint8_t*)(((v25 & 0xf) << 2) + 0);
            } else if (v24 == 2) {
                v25 = *(uint8_t*)(v11 + v12 + 1);
                v26 = *(uint8_t*)(v11 + v12);
                v27 = (uint8_t *)(v9 + v13);
                v28 = *(uint8_t*)(((((uint32_t)v25 >> 4) & 0xffffffffffffffcf) | ((v26 & 3) << 4)) + 0);
                *v27 = *(uint8_t*)((v26 >> 2) + 0);
                v27[1] = v28;
                v27[2] = *(uint8_t*)(((v25 & 0xf) << 2) + 0);
            }
            if (!v7) memset(v9 + (v8 - v6), 0x3d, v6);
            uint64_t v29 = objc_alloc(global /* NSString */) ;
            v3 = objc_msgSend_initWithBytesNoCopy_length_encoding_freeWhenDone(v29  ); 
        }
    }
    objc_release(v1) ;
    return objc_autoreleaseReturnValue(v3) ; 
}



void landing_pad(uint64_t x0) {
    objc_end_catch();
    _Unwind_Resume(x0) ;
    __no_fallthrough(); 
}
