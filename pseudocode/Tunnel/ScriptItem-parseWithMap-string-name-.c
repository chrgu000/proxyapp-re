uint64_t _ScriptItem_parseWithMap_string_name(uint64_t x0, uint64_t x1, uint64_t x2, uint64_t x3, uint64_t x4) {
    uint64_t local_a0, local_70, local_68, local_80, local_78, local_98;
    extern uint64_t global;
    bool v29;
    uint64_t v5, v6, v7, v18, v19, v21, v25, v26, v27, v28, v31, v32, v33, v34, v35;
    uint64_t v1 = objc_retain(x2) ;
    uint64_t v2 = objc_retain(x3) ;
    uint64_t v3 = objc_retain(x4) ;
    uint64_t v4 = objc_msgSend_length(v3  ); 
    if (v4 == 0) {
        v5 = x0;
    } else {
        v6 = (uint64_t)&_DefaultRuneLocale /* 0, import pointer */;
        v7 = 0;
        while (true) {
            uint64_t v8 = objc_msgSend_characterAtIndex(v3  ); 
            if ((uint32_t)v8 > 0x7f) {
                if ((uint32_t)__maskrune(v8, 0x4000)  != 0) goto L_;
            } else if ((*(uint32_t*)(v6 + ((uint64_t)(uint32_t)v8 << 2) + 0x3c) & 0x4000) != 0) {
                goto L_;
            }
            v7 = v7 + 1;
            if (v4 == v7) {
                v5 = x0;
                break;
            }
        }
    }
L_:
    uint64_t v9 = objc_retainAutoreleasedReturnValue(objc_msgSend_objectForKeyedSubscript(v1  )) ; 
    objc_release(v9) ;
    if (v9 != 0) {
        uint64_t v10 = global;
        uint64_t v11 = objc_retainAutoreleasedReturnValue(objc_msgSend_substringFromIndex(v3  )) ; 
        local_a0 = v11;
        local_98 = v2;
        uint64_t v12 = objc_retainAutoreleasedReturnValue(objc_msgSend_stringWithFormat(v10  /* NSString */ )) ; 
        objc_release(v2) ;
        objc_release(v11) ;
        objc_msgSend_parseWithMap_string(v5  ); 
        uint64_t v13 = objc_retainAutoreleasedReturnValue(objc_msgSend_objectForKeyedSubscript(v1  )) ; 
        objc_msgSend_setObject_forKeyedSubscript(v1  ); 
        objc_release(v13) ;
        v2 = v12;
    }
    objc_release(v3) ;
    objc_release(v2) ;
    return objc_release(v1) ; 
L_:
    uint64_t v14 = objc_retainAutoreleasedReturnValue(objc_msgSend_substringToIndex(v3  )) ; 
    uint64_t v15 = objc_retainAutoreleasedReturnValue(objc_msgSend_lowercaseString(v14  )) ; 
    objc_release(v14) ;
    uint32_t v16 = objc_msgSend_isEqualToString(v15  ); 
    local_70 = v15;
    local_68 = v2;
    if (v16 == 0) {
        uint64_t v17 = objc_msgSend_isEqualToString(v15  ); 
        if (v17 & 1) {
        L_:
            objc_msgSend_setObject_forKeyedSubscript(v1  ); 
            v18 = v7 + 1;
            if (v18 >= v4) {
                v5 = x0;
            } else {
                v19 = 0x7fffffffffffffff;
                while (true) {
                    uint64_t v20 = objc_msgSend_characterAtIndex(v3  ); 
                    if ((uint32_t)v20 > 0x7f) {
                        if ((uint32_t)__maskrune(v20, 0x4000)  != 0) {
                            if (v19 != 0x7fffffffffffffff) {
                                v5 = x0;
                                v21 = objc_retainAutoreleasedReturnValue(objc_msgSend_substringWithRange(v3  )) ; 
                                objc_msgSend_setObject_forKeyedSubscript(v1  ); 
                                objc_release(v21) ;
                                break;
                            }
                            v19 = 0x7fffffffffffffff;
                        } else {
                            v19 = v19 == 0x7fffffffffffffff ? v18 : v19;
                        }
                    } else if ((*(uint32_t*)(v6 + ((uint64_t)(uint32_t)v20 << 2) + 0x3c) & 0x4000) == 0) {
                        v19 = v19 == 0x7fffffffffffffff ? v18 : v19;
                    } else if (v19 != 0x7fffffffffffffff) {
                        v5 = x0;
                        v21 = objc_retainAutoreleasedReturnValue(objc_msgSend_substringWithRange(v3  )) ;
                        objc_msgSend_setObject_forKeyedSubscript(v1  );
                        objc_release(v21) ;
                        break;
                    } else {
                        v19 = 0x7fffffffffffffff;
                    }
                    v18 = v18 + 1;
                    if (v4 == v18) {
                        v5 = x0;
                        break;
                    }
                }
            }
        } else {
            uint64_t v22 = objc_msgSend_isEqualToString(v15  ); 
            if (v22 & 1) goto L_;
            uint64_t v23 = objc_msgSend_isEqualToString(v15  ); 
            if (v23 & 1) goto L_;
            uint64_t v24 = objc_msgSend_isEqualToString(v15  ); 
            if (v24 & 1) goto L_;
            if ((uint32_t)objc_msgSend_isEqualToString(v15  ) != 0) goto L_; 
            v5 = x0;
        }
    } else {
        objc_msgSend_setObject_forKeyedSubscript(v1  ); 
        v25 = v7 + 1;
        if (v25 >= v4) {
            v26 = 0x7fffffffffffffff;
            v5 = x0;
            v27 = 0x7fffffffffffffff;
        } else {
            local_80 = v1;
            local_78 = 0x7fffffffffffffff;
            v26 = 0x7fffffffffffffff;
            v28 = 0;
            v27 = 0x7fffffffffffffff;
            v29 = 0;
            while (true) {
                uint64_t v30 = objc_msgSend_characterAtIndex(v3  ); 
                if ((uint32_t)v30 > 0x7f) {
                    if ((uint32_t)__maskrune(v30, 0x4000)  != 0) {
                        v26 = v29 == 0 ? v25 : v26;
                        if (v28 != 0) {
                            v1 = local_80;
                            break;
                        }
                        v29 = 1;
                    } else if ((uint32_t)v30 == 0x22) {
                        v31 = local_78;
                        if (v31 != 0x7fffffffffffffff) {
                            v28 = v25 - v31;
                            v32 = objc_retainAutoreleasedReturnValue(objc_msgSend_substringWithRange(v3  )) ; 
                            v33 = local_80;
                            objc_msgSend_setObject_forKeyedSubscript(v33  ); 
                            objc_release(v32) ;
                            v29 = 0;
                        } else {
                            v34 = v7 + 2;
                            local_78 = v34;
                            v29 = 0;
                        }
                    } else if ((uint32_t)v30 == 0x27) {
                        v31 = local_78;
                        if (v31 != 0x7fffffffffffffff) {
                            v28 = v25 - v31;
                            v32 = objc_retainAutoreleasedReturnValue(objc_msgSend_substringWithRange(v3  )) ;
                            v33 = local_80;
                            objc_msgSend_setObject_forKeyedSubscript(v33  );
                            objc_release(v32) ;
                            v29 = 0;
                        } else {
                            v34 = v25 + 1;
                            local_78 = v34;
                            v29 = 0;
                        }
                    } else if ((uint32_t)v30 == 0x3d) {
                        v35 = objc_retainAutoreleasedReturnValue(objc_msgSend_substringWithRange(v3  )) ; 
                        v1 = local_80;
                        objc_msgSend_setObject_forKeyedSubscript(v1  ); 
                        objc_release(v35) ;
                        break;
                    } else {
                        v27 = v27 == 0x7fffffffffffffff ? v25 : v27;
                        v29 = 0;
                    }
                } else if ((*(uint32_t*)(v6 + ((uint64_t)(uint32_t)v30 << 2) + 0x3c) & 0x4000) == 0) {
                    if ((uint32_t)v30 == 0x22) {
                        v31 = local_78;
                        if (v31 != 0x7fffffffffffffff) {
                            v28 = v25 - v31;
                            v32 = objc_retainAutoreleasedReturnValue(objc_msgSend_substringWithRange(v3  )) ;
                            v33 = local_80;
                            objc_msgSend_setObject_forKeyedSubscript(v33  );
                            objc_release(v32) ;
                            v29 = 0;
                        } else {
                            v34 = v7 + 2;
                            local_78 = v34;
                            v29 = 0;
                        }
                    } else if ((uint32_t)v30 == 0x27) {
                        v31 = local_78;
                        if (v31 != 0x7fffffffffffffff) {
                            v28 = v25 - v31;
                            v32 = objc_retainAutoreleasedReturnValue(objc_msgSend_substringWithRange(v3  )) ;
                            v33 = local_80;
                            objc_msgSend_setObject_forKeyedSubscript(v33  );
                            objc_release(v32) ;
                            v29 = 0;
                        } else {
                            v34 = v25 + 1;
                            local_78 = v34;
                            v29 = 0;
                        }
                    } else {
                        if ((uint32_t)v30 == 0x3d) {
                            v35 = objc_retainAutoreleasedReturnValue(objc_msgSend_substringWithRange(v3  )) ;
                            v1 = local_80;
                            objc_msgSend_setObject_forKeyedSubscript(v1  );
                            objc_release(v35) ;
                            goto L_;
                        }
                        v27 = v27 == 0x7fffffffffffffff ? v25 : v27;
                        v29 = 0;
                    }
                } else {
                    v26 = v29 == 0 ? v25 : v26;
                    if (v28 != 0) {
                        v1 = local_80;
                        break;
                    }
                    v29 = 1;
                }
                uint64_t v36 = v25 + 1;
                if (v4 == v36) {
                    v1 = local_80;
                    break;
                }
                v7 = v25;
                v25 = v36;
            }
        L_:
            v5 = x0;
        }
        v21 = objc_retainAutoreleasedReturnValue(objc_msgSend_objectForKeyedSubscript(v1  )) ; 
        if (v21 != 0 || v26 == 0x7fffffffffffffff) {
            objc_release(v21) ;
        } else if (v27 != 0x7fffffffffffffff) {
            v21 = objc_retainAutoreleasedReturnValue(objc_msgSend_substringWithRange(v3  )) ;
            objc_msgSend_setObject_forKeyedSubscript(v1  );
            objc_release(v21) ;
        }
    }
    objc_release(local_70) ;
    v2 = local_68;
    goto L_;
}
