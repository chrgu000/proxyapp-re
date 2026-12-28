struct s_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint8_t pad_10[0x20];
};

uint64_t _ConfigUploadViewController_dealloc(uint64_t x0) {
    extern uint64_t global;
    struct s_1 local_30;
    extern int32_t global;
    uint64_t v1 = x0 + (uint64_t)global;
    uint64_t v2 = *(uint64_t*)v1;
    objc_msgSend_stop(v2  ); 
    uint64_t v3 = *(uint64_t*)v1;
    *(uint64_t*)v1 = 0;
    objc_release(v3) ;
    uint64_t v4 = global;
    local_30.field_0 = x0;
    local_30.field_8 = v4;
    return objc_msgSendSuper2(&local_30, "dealloc") ; 
}
