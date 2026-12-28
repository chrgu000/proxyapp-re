uint64_t _ServerGroup_isSubscribe(uint64_t x0) {
    uint64_t v1 = objc_retainAutoreleasedReturnValue(objc_msgSend_servers()) ; 
    uint64_t v2 = objc_msgSend_count(v1  ); 
    objc_release(v1) ;
    if (v2 == 0) return 0;
    uint64_t v3 = objc_retainAutoreleasedReturnValue(objc_msgSend_servers(x0  )) ; 
    uint64_t v4 = objc_retainAutoreleasedReturnValue(objc_msgSend_firstObject(v3  )) ; 
    objc_release(v3) ;
    uint64_t v5 = objc_msgSend_isSubscribe(v4  ); 
    objc_release(v4) ;
    return v5;
}
