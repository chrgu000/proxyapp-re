uint64_t _ScriptItem_initWithDictionary(uint64_t x0, uint64_t x1, uint64_t x2) {
    uint64_t v1 = objc_retain(x2) ;
    uint64_t v2 = objc_msgSend_init(x0  ); 
    if (v2 != 0) {
        objc_msgSend_setKv(v2  ); 
        uint64_t v3 = objc_retainAutoreleasedReturnValue(objc_msgSend_objectForKeyedSubscript(v1  )) ; 
        objc_release(v3) ;
        if (v3 != 0) {
            uint64_t v4 = objc_retainAutoreleasedReturnValue(objc_msgSend_objectForKeyedSubscript(v1  )) ; 
            uint64_t v5 = *(uint64_t*)(v2 + 0x48);
            *(uint64_t*)(v2 + 0x48) = v4;
            objc_release(v5) ;
        }
    }
    objc_release(v1) ;
    return v2;
}
