uint64_t _ScriptRequestTask_context() {
    uint64_t v1 = objc_retainAutoreleasedReturnValue(objc_msgSend_urlOrOptions()) ; 
    uint64_t v2 = objc_retainAutoreleasedReturnValue(objc_msgSend_value(v1  )) ; 
    uint64_t v3 = objc_retainAutoreleasedReturnValue(objc_msgSend_context(v2  )) ; 
    objc_release(v2) ;
    objc_release(v1) ;
    return objc_autoreleaseReturnValue(v3) ; 
}
