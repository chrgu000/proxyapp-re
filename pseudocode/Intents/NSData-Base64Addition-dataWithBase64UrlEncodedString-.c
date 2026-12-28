uint64_t _NSData_Base64Addition_dataWithBase64UrlEncodedString(uint64_t x0) {
    extern uint64_t global;
    uint64_t v1 = global;
    uint64_t v2 = objc_retainAutoreleasedReturnValue(objc_msgSend_base64StringFromBase64UrlEncodedString(v1  /* Base64Codec */ )) ; 
    uint64_t v3 = objc_retainAutoreleasedReturnValue(objc_msgSend_dataWithBase64String(x0  )) ; 
    objc_release(v2) ;
    return objc_autoreleaseReturnValue(v3) ; 
}
