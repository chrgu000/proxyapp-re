uint64_t _ScriptRequestTask_fire() {
    uint64_t v1 = objc_retainAutoreleasedReturnValue(objc_msgSend_request()) ; 
    objc_msgSend_doRequestTask(v1  ); 
    return objc_release(v1) ; 
}
