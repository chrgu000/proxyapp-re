uint64_t _NSString_HTTPHeader_px_httpHeaderItem(uint64_t x0) {
    extern uint64_t global;
    uint64_t v4;
    uint64_t v1 = global;
    uint64_t v2 = objc_retainAutoreleasedReturnValue(objc_msgSend_whitespaceAndNewlineCharacterSet(v1  /* NSCharacterSet */ )) ; 
    uint64_t v3 = objc_retainAutoreleasedReturnValue(objc_msgSend_stringByTrimmingCharactersInSet(x0  )) ; 
    objc_release(v2) ;
    if (objc_msgSend_length(v3  ) == 0) { 
        v4 = objc_retain(v3) ;
    } else {
        uint64_t v5 = global;
        uint64_t v6 = objc_retainAutoreleasedReturnValue(objc_msgSend_newlineCharacterSet(v5  /* NSCharacterSet */ )) ; 
        uint64_t v7 = objc_retainAutoreleasedReturnValue(objc_msgSend_px_componentsSeparatedByCharactersInSet(v3  )) ; 
        objc_release(v6) ;
        if (objc_msgSend_count(v7  ) != 1) { 
            v4 = objc_retainAutoreleasedReturnValue(objc_msgSend_componentsJoinedByString(v7  )) ; 
        } else {
            v4 = objc_retain(v3) ;
        }
        objc_release(v7) ;
    }
    objc_release(v3) ;
    return objc_autoreleaseReturnValue(v4) ; 
}
