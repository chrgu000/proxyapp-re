uint64_t _NSString_Base64Addition_stringFromBase64String() {
    extern uint64_t global, global;
    uint64_t v1 = global;
    uint64_t v2 = objc_retainAutoreleasedReturnValue(objc_msgSend_dataFromBase64String(v1  /* Base64Codec */ )) ; 
    uint64_t v3 = objc_alloc(global /* NSString */) ;
    uint64_t v4 = objc_msgSend_initWithData_encoding(v3  ); 
    objc_release(v2) ;
    return objc_autoreleaseReturnValue(v4) ; 
}
