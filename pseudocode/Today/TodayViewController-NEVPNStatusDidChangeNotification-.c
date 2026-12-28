uint64_t _TodayViewController_NEVPNStatusDidChangeNotification(uint64_t x0, uint64_t x1, uint64_t x2) {
    uint64_t v1 = objc_retainAutoreleasedReturnValue(objc_msgSend_object(x2  )) ; 
    if (objc_msgSend_status(v1  ) != 3) objc_msgSend_status(v1  );  
    uint64_t v2 = objc_retainAutoreleasedReturnValue(objc_msgSend_switchItem(x0  )) ; 
    objc_msgSend_setOn(v2  ); 
    objc_release(v2) ;
    return objc_release(v1) ; 
}
