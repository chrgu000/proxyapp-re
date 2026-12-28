uint64_t _ScriptItem_toggle(uint64_t x0) {
    uint64_t v1 = objc_retainAutoreleasedReturnValue(objc_msgSend_kv()) ; 
    uint64_t v2 = objc_msgSend_mutableCopy(v1  ); 
    objc_release(v1) ;
    objc_msgSend_isEnabled(x0  ); 
    objc_msgSend_setObject_forKeyedSubscript(v2  ); 
    objc_msgSend_setKv(x0  ); 
    return objc_release(v2) ; 
}
