uint64_t _ScriptItem_objectForKeyedSubscript(uint64_t x0, uint64_t x1, uint64_t x2) {
    uint64_t v1 = objc_retain(x2) ;
    uint64_t v2 = objc_retainAutoreleasedReturnValue(objc_msgSend_kv(x0  )) ; 
    uint64_t v3 = objc_retainAutoreleasedReturnValue(objc_msgSend_objectForKey(v2  )) ; 
    objc_release(v1) ;
    objc_release(v2) ;
    return objc_autoreleaseReturnValue(v3) ; 
}
