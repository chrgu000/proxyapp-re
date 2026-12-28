uint64_t _NSString_Base64Addition_base64UrlEncodedString() {
    extern uint64_t global;
    uint64_t v1 = global;
    uint64_t v2 = objc_retainAutoreleasedReturnValue(objc_msgSend_base64String()) ; 
    uint64_t v3 = objc_retainAutoreleasedReturnValue(objc_msgSend_base64UrlEncodedStringFromBase64String(v1  /* Base64Codec */ )) ; 
    objc_release(v2) ;
    return objc_autoreleaseReturnValue(v3) ; 
}
