uint64_t _ConfigUploadViewController_webUploader_didUploadFileAtPath(uint64_t x0, uint64_t x1, uint64_t x2, uint64_t x3) {
    extern uint64_t global, global, global;
    uint64_t v1 = global;
    uint64_t v2 = global;
    uint64_t v3 = objc_retain(x3) ;
    uint64_t v4 = objc_retainAutoreleasedReturnValue(objc_msgSend_sharedInstance(v2  /* Bundle */ )) ; 
    uint64_t v5 = objc_retainAutoreleasedReturnValue(objc_msgSend_localizedStringForKey(v4  )) ; 
    objc_msgSend_showSuccessWithStatus(v1  /* SVProgressHUD */ ); 
    objc_release(v5) ;
    objc_release(v4) ;
    uint64_t v6 = global;
    uint64_t v7 = objc_retainAutoreleasedReturnValue(objc_msgSend_defaultCenter(v6  /* NSNotificationCenter */ )) ; 
    objc_msgSend_postNotificationName_object(v7  ); 
    objc_release(v3) ;
    return objc_release(v7) ; 
}
