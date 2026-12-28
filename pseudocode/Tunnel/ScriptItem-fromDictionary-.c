uint64_t _ScriptItem_fromDictionary(uint64_t x0, uint64_t x1, uint64_t x2) {
    extern uint64_t global;
    uint64_t v1 = global;
    uint64_t v2 = objc_retain(x2) ;
    uint64_t v3 = objc_alloc(v1 /* ScriptItem */) ;
    uint64_t v4 = objc_msgSend_initWithDictionary(v3  ); 
    objc_release(v2) ;
    return objc_autoreleaseReturnValue(v4) ; 
}
