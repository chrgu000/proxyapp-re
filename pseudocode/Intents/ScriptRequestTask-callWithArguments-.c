uint64_t _ScriptRequestTask_callWithArguments(uint64_t x0, uint64_t x1, uint64_t x2) {
    uint64_t v1 = objc_retain(x2) ;
    uint64_t v2 = objc_retain(x0) ;
    uint64_t v3 = objc_retainAutoreleasedReturnValue(objc_msgSend_callback(v2  )) ; 
    uint64_t v4 = objc_retainAutoreleasedReturnValue(objc_msgSend_value(v3  )) ; 
    objc_release(v4) ;
    objc_release(v3) ;
    if (v4 != 0) {
        uint64_t v5 = objc_retainAutoreleasedReturnValue(objc_msgSend_callback(v2  )) ; 
        uint64_t v6 = objc_retainAutoreleasedReturnValue(objc_msgSend_value(v5  )) ; 
        objc_unsafeClaimAutoreleasedReturnValue(objc_msgSend_callWithArguments(v6  )) ; 
        objc_release(v6) ;
        objc_release(v5) ;
    }
    uint64_t v7 = objc_retainAutoreleasedReturnValue(objc_msgSend_request(v2  )) ; 
    objc_release(v7) ;
    if (v7 != 0) {
        uint64_t v8 = objc_retainAutoreleasedReturnValue(objc_msgSend_request(v2  )) ; 
        objc_msgSend_removeTask(v8  ); 
        objc_release(v8) ;
    }
    objc_release(v2) ;
    return objc_release(v1) ; 
}
