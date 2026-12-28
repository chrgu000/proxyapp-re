uint64_t _ScriptItem_skipProxy() {
    uint64_t v3;
    uint64_t v1 = objc_retainAutoreleasedReturnValue(objc_msgSend_kv()) ; 
    uint64_t v2 = objc_retainAutoreleasedReturnValue(objc_msgSend_objectForKeyedSubscript(v1  )) ; 
    objc_release(v1) ;
    if (objc_msgSend_length(v2  ) == 0) { 
        v3 = 0;
    } else {
        uint64_t v4 = objc_msgSend_isEqualToString(v2  ); 
        if ((v4 & 1) == 0) {
            v3 = objc_msgSend_isEqualToString(v2  ); 
        } else {
            v3 = 1;
        }
    }
    objc_release(v2) ;
    return v3;
}
