uint64_t _ScriptItem_jsvar(uint64_t *x0) {
    uint64_t v4;
    uint64_t v1 = x0[8];
    if (v1 == 0) {
        uint64_t v2 = objc_retainAutoreleasedReturnValue(objc_msgSend_type(x0  )) ; 
        uint32_t v3 = objc_msgSend_hasPrefix(v2  ); 
        objc_release(v2) ;
        v4 = objc_retainAutoreleasedReturnValue(objc_msgSend_type(x0  )) ; 
        if (v3 != 0) {
            uint64_t v5 = objc_retainAutoreleasedReturnValue(objc_msgSend_substringFromIndex(v4  )) ; 
            uint64_t v6 = x0[8];
            x0[8] = v5;
            objc_release(v6) ;
        } else {
            uint32_t v7 = objc_msgSend_hasPrefix(v4  ); 
            objc_release(v4) ;
            if (v7 == 0) {
                uint64_t v8 = objc_retainAutoreleasedReturnValue(objc_msgSend_type(x0  )) ; 
                v4 = x0[8];
                x0[8] = v8;
            } else {
                v4 = x0[8];
                x0[8] = (uint64_t)CFSTR("request") /* 0 */;
            }
        }
        objc_release(v4) ;
        v1 = x0[8];
    }
    return objc_autoreleaseReturnValue(objc_retain(v1) ) ; 
}
