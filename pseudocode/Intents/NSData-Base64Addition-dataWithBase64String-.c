uint64_t _NSData_Base64Addition_dataWithBase64String() {
    extern uint64_t global;
    uint64_t v1 = global;
    return objc_msgSend_dataFromBase64String(v1  /* Base64Codec */ );  
}
