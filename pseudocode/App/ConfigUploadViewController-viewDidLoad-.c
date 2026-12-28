struct s_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint8_t pad_10[0x30];
};

uint64_t _ConfigUploadViewController_viewDidLoad(uint64_t x0) {
    extern uint64_t global, global, global, global;
    struct s_1 local_40;
    extern int32_t global;
    uint64_t v1 = global;
    local_40.field_0 = x0;
    local_40.field_8 = v1;
    objc_msgSendSuper2(&local_40, "viewDidLoad") ; 
    uint64_t v2 = objc_alloc_init(global /* ConfigWebUploader */) ;
    uint64_t v3 = x0 + (uint64_t)global;
    uint64_t v4 = *(uint64_t*)v3;
    *(uint64_t*)v3 = v2;
    objc_release(v4) ;
    uint64_t v5 = *(uint64_t*)v3;
    objc_msgSend_setDelegate(v5  ); 
    uint64_t v6 = *(uint64_t*)v3;
    uint64_t v7 = objc_msgSend_startWithPort_bonjourName(v6  ); 
    if (!(v7 & 1)) {
        uint64_t v8 = global;
        uint64_t v9 = global;
        uint64_t v10 = objc_retainAutoreleasedReturnValue(objc_msgSend_sharedInstance(v9  /* Bundle */ )) ; 
        uint64_t v11 = objc_retainAutoreleasedReturnValue(objc_msgSend_localizedStringForKey(v10  )) ; 
        objc_msgSend_showErrorWithStatus(v8  /* SVProgressHUD */ ); 
        objc_release(v11) ;
        objc_release(v10) ;
    }
    return objc_msgSend_setupTableViewManager(x0  ); 
}
