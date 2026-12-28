uint64_t _NSString_Base64Addition_stringFromBase64UrlEncodedString(uint64_t x0) {
    extern uint64_t global;
    uint64_t v1 = global;
    uint64_t v2 = objc_retainAutoreleasedReturnValue(objc_msgSend_base64StringFromBase64UrlEncodedString(v1  /* Base64Codec */ )) ; 
    uint64_t v3 = objc_retainAutoreleasedReturnValue(objc_msgSend_stringFromBase64String(x0  )) ; 
    objc_release(v2) ;
    return objc_autoreleaseReturnValue(v3) ; 
}
