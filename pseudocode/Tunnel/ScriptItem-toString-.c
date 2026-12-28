uint64_t _ScriptItem_toString(uint64_t x0) {
    uint64_t local_48, local_40, local_30, local_28;
    extern uint64_t global, global;
    code_ptr_t local_38;
    uint64_t v1 = objc_opt_new(global /* NSMutableArray */) ;
    uint64_t v2 = objc_retainAutoreleasedReturnValue(objc_msgSend_kv(x0  )) ; 
    local_48 = (uint64_t)&_NSConcreteStackBlock /* 0, import pointer */;
    local_40 = global;
    local_38 = entry;
    local_30 = (uint64_t)&global;
    local_28 = v1;
    uint64_t v3 = objc_retain(v1) ;
    objc_msgSend_enumerateKeysAndObjectsUsingBlock(v2  ); 
    objc_release(v2) ;
    uint64_t v4 = objc_retainAutoreleasedReturnValue(objc_msgSend_componentsJoinedByString(v3  )) ; 
    objc_release(local_28) ;
    objc_release(v3) ;
    return objc_autoreleaseReturnValue(v4) ; 
}
