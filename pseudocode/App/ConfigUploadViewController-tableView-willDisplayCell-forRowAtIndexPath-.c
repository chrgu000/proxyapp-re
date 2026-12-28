uint64_t _ConfigUploadViewController_tableView_willDisplayCell_forRowAtIndexPath(uint64_t x0, uint64_t x1, uint64_t x2, uint64_t x3) {
    uint64_t v1 = objc_retainAutoreleasedReturnValue(objc_msgSend_textLabel(x3  )) ; 
    objc_msgSend_setNumberOfLines(v1  ); 
    return objc_release(v1) ; 
}
