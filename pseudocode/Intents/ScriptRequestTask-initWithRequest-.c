struct s_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint8_t pad_10[0x20];
};

uint64_t _ScriptRequestTask_initWithRequest(uint64_t x0, uint64_t x1, uint64_t x2) {
    extern uint64_t global;
    struct s_1 local_30;
    uint64_t v1 = objc_retain(x2) ;
    uint64_t v2 = global;
    local_30.field_0 = x0;
    local_30.field_8 = v2;
    uint64_t v3 = objc_msgSendSuper2(&local_30, "init") ; 
    if (v3 != 0) objc_msgSend_setRequest(v3  ); 
    objc_release(v1) ;
    return v3;
}
