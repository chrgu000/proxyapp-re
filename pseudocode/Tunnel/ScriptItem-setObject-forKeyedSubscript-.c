uint64_t _ScriptItem_setObject_forKeyedSubscript(uint64_t *x0, uint64_t x1, uint64_t x2, uint64_t x3) {
    uint64_t v1 = objc_retain(x2) ;
    uint64_t v2 = objc_retain(x3) ;
    if (x0[4] == 0) {
        uint64_t v3 = objc_retainAutoreleasedReturnValue(objc_msgSend_kv(x0  )) ; 
        uint64_t v4 = objc_msgSend_mutableCopy(v3  ); 
        uint64_t v5 = x0[4];
        x0[4] = v4;
        objc_release(v5) ;
        objc_release(v3) ;
        objc_msgSend_setKv(x0  ); 
    }
    uint64_t v6 = x0[4];
    if (v1 == 0) {
        objc_msgSend_removeObjectForKey(v6  ); 
    } else {
        objc_msgSend_setObject_forKeyedSubscript(v6  ); 
    }
    objc_release(v2) ;
    return objc_release(v1) ; 
}
