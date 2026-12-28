uint64_t _ScriptItem_engine() {
    uint64_t v1 = objc_retainAutoreleasedReturnValue(objc_msgSend_kv()) ; 
    uint64_t v2 = objc_retainAutoreleasedReturnValue(objc_msgSend_objectForKeyedSubscript(v1  )) ; 
    uint64_t v3 = v2 == 0 ? (uint64_t)CFSTR("jsc") /* 0 */ : v2;
    objc_retainAutoreleaseReturnValue(v3) ;
    objc_release(v2) ;
    objc_release(v1) ;
    return v3;
}
