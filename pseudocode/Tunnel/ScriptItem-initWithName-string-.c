uint64_t _ScriptItem_initWithName_string(uint64_t x0, uint64_t x1, uint64_t x2, uint64_t x3) {
    uint64_t v1 = objc_retain(x2) ;
    uint64_t v2 = objc_retain(x3) ;
    uint64_t v3 = objc_msgSend_init(x0  ); 
    if (v3 != 0) {
        uint64_t v4 = objc_retainAutoreleasedReturnValue(objc_msgSend_parseString_name_argument(v3  )) ; 
        objc_msgSend_setKv(v3  ); 
        objc_release(v4) ;
    }
    objc_release(v2) ;
    objc_release(v1) ;
    return v3;
}
