uint64_t _ScriptItem_isEnabled() {
    uint64_t v3, v4;
    uint64_t v1 = objc_retainAutoreleasedReturnValue(objc_msgSend_kv()) ; 
    uint64_t v2 = objc_retainAutoreleasedReturnValue(objc_msgSend_objectForKeyedSubscript(v1  )) ; 
    objc_release(v1) ;
    if (v2 == 0 || objc_msgSend_length(v2  ) == 0 || (v4 = objc_msgSend_isEqualToString(v2  ), (v4 & 1) != 0)) {  
        v3 = 1;
    } else {
        v3 = objc_msgSend_isEqualToString(v2  ); 
    }
    objc_release(v2) ;
    return v3;
}
