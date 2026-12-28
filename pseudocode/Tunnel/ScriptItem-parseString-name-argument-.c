uint64_t _ScriptItem_parseString_name_argument(uint64_t x0, uint64_t x1, uint64_t x2, uint64_t x3, uint64_t x4) {
    extern uint64_t global;
    uint64_t v1 = objc_retain(x2) ;
    uint64_t v2 = objc_retain(x4) ;
    uint64_t v3 = global;
    uint64_t v4 = objc_retain(x3) ;
    uint64_t v5 = objc_opt_new(v3 /* NSMutableDictionary */) ;
    objc_msgSend_parseWithMap_string(x0  ); 
    uint64_t v6 = objc_retainAutoreleasedReturnValue(objc_msgSend_objectForKeyedSubscript(v5  )) ; 
    objc_release(v6) ;
    if (v6 == 0) {
        objc_msgSend_parseWithMap_string_name(x0  ); 
    } else {
        objc_msgSend_setObject_forKeyedSubscript(v5  ); 
    }
    objc_release(v4) ;
    if (v2 != 0 && objc_msgSend_length(v2  ) != 0) objc_msgSend_setObject_forKeyedSubscript(v5  );  
    objc_release(v2) ;
    objc_release(v1) ;
    return objc_autoreleaseReturnValue(v5) ; 
}
