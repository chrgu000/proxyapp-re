uint64_t _NSString_Base64Addition_base64String(uint64_t x0, uint64_t x1) {
    extern uint64_t global;
    uint64_t v1 = objc_retainAutoreleasedReturnValue(objc_msgSend_dataUsingEncoding(x0  )) ; 
    uint64_t v2 = global;
    uint64_t v3 = objc_retainAutoreleasedReturnValue(objc_msgSend_base64StringFromData(v2  /* Base64Codec */ )) ; 
    objc_release(v1) ;
    return objc_autoreleaseReturnValue(v3) ; 
}
