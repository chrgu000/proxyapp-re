uint64_t _ScriptItem_parseWithMap_string(uint64_t x0, uint64_t x1, uint64_t x2, uint64_t x3) {
    uint64_t local_68;
    uint32_t v10;
    uint64_t v5, v6, v7, v8, v15;
    local_68 = objc_retain(x2) ;
    uint64_t v1 = objc_retain(x3) ;
    uint64_t v2 = objc_msgSend_length(v1  ); 
    if (v2 == 0) {
        objc_release(v1) ;
        return objc_release(local_68) ; 
    }
    uint64_t v3 = (uint64_t)&_DefaultRuneLocale /* 0, import pointer */;
    uint64_t v4 = v2;
    do {
        if ((uint32_t)objc_msgSend_characterAtIndex(v1  ) != 0x3d) { 
            v2 = v2 - 1;
        } else {
            v5 = v2;
            while (true) {
                v6 = v5 - 1;
                if (v5 == 1) {
                    v7 = 0;
                    v8 = 0;
                    break;
                }
                uint64_t v9 = objc_msgSend_characterAtIndex(v1  ); 
                if ((uint32_t)v9 > 0x7f) {
                    v10 = __maskrune(v9, 0x4000) ;
                } else {
                    v10 = *(uint32_t*)(v3 + ((uint64_t)(uint32_t)v9 << 2) + 0x3c) & 0x4000;
                }
                if (v10 == 0) {
                    v7 = 0;
                    v8 = v6;
                    while (true) {
                        uint64_t v11 = v8 - 1;
                        uint64_t v12 = objc_msgSend_characterAtIndex(v1  ); 
                        if ((uint32_t)v12 > 0x7f) {
                            if ((uint32_t)__maskrune(v12, 0x4000)  != 0) {
                                v7 = v7 + 1;
                                if (v8 == 1) {
                                    v8 = 0;
                                    break;
                                }
                                v8 = v11;
                            } else if ((uint32_t)v12 == 0x3d) {
                                if (v8 == 1) {
                                    v2 = v8;
                                    v6 = v11;
                                    v8 = 0;
                                    break;
                                }
                                v2 = v8;
                                v6 = v11;
                                v8 = v11;
                            } else if ((uint32_t)v12 == 0x2c) {
                                if (v6 >= v8) break;
                                objc_release(v1) ;
                                return objc_release(local_68) ; 
                            } else if (v8 != 1) {
                                v7 = 0;
                                v8 = v11;
                            } else {
                                v7 = 0;
                                v8 = 0;
                                break;
                            }
                        } else if ((*(uint32_t*)(v3 + ((uint64_t)(uint32_t)v12 << 2) + 0x3c) & 0x4000) == 0) {
                            if ((uint32_t)v12 == 0x3d) {
                                if (v8 == 1) {
                                    v2 = v8;
                                    v6 = v11;
                                    v8 = 0;
                                    break;
                                }
                                v2 = v8;
                                v6 = v11;
                                v8 = v11;
                            } else if ((uint32_t)v12 == 0x2c) {
                                if (v6 >= v8) break;
                                objc_release(v1) ;
                                return objc_release(local_68) ; 
                            } else if (v8 != 1) {
                                v7 = 0;
                                v8 = v11;
                            } else {
                                v7 = 0;
                                v8 = 0;
                                break;
                            }
                        } else {
                            v7 = v7 + 1;
                            if (v8 == 1) {
                                v8 = 0;
                                break;
                            }
                            v8 = v11;
                        }
                    }
                    break;
                }
                v5 = v6;
            }
            if (v6 - v8 <= v7) break;
            uint64_t v13 = objc_retainAutoreleasedReturnValue(objc_msgSend_substringWithRange(v1  )) ; 
            uint64_t v14 = objc_retainAutoreleasedReturnValue(objc_msgSend_lowercaseString(v13  )) ; 
            objc_release(v13) ;
            if (v2 >= v4) {
                v15 = v2;
            } else {
                v15 = v2;
                while (true) {
                    uint64_t v16 = objc_msgSend_characterAtIndex(v1  ); 
                    if ((uint32_t)v16 > 0x7f) {
                        if ((uint32_t)__maskrune(v16, 0x4000)  == 0 && (uint32_t)v16 != 0x27 && (uint32_t)v16 != 0x22) break;
                    } else if ((*(uint32_t*)(v3 + ((uint64_t)(uint32_t)v16 << 2) + 0x3c) & 0x4000) == 0) {
                        if ((uint32_t)v16 != 0x27 && (uint32_t)v16 != 0x22) break;
                    }
                    v15 = v15 + 1;
                    if (v4 == v15) {
                        v15 = v4;
                        break;
                    }
                }
            }
            if (v4 - 1 > v15) {
                while (true) {
                    uint64_t v17 = v4 - 1;
                    uint64_t v18 = objc_msgSend_characterAtIndex(v1  ); 
                    if ((uint32_t)v18 > 0x7f) {
                        if ((uint32_t)__maskrune(v18, 0x4000)  == 0) {
                            if ((uint32_t)v18 > 0x2c || (__shift_left64(1, (uint64_t)(uint32_t)v18 & 0x3f) & 0x108400000000) == 0) break;
                        }
                    } else if ((*(uint32_t*)(v3 + ((uint64_t)(uint32_t)v18 << 2) + 0x3c) & 0x4000) == 0) {
                        if ((uint32_t)v18 > 0x2c || (__shift_left64(1, (uint64_t)(uint32_t)v18 & 0x3f) & 0x108400000000) == 0) break;
                    }
                    if (v4 - 2 <= v15) break;
                    v4 = v17;
                }
            }
            uint64_t v19 = objc_retainAutoreleasedReturnValue(objc_msgSend_substringWithRange(v1  )) ; 
            if ((uint32_t)objc_msgSend_isEqualToString(v14  ) == 0) { 
                uint64_t v20 = local_68;
                objc_msgSend_setObject_forKeyedSubscript(v20  ); 
                if (v8 != 0) goto L_;
            } else {
                uint64_t v21 = objc_retainAutoreleasedReturnValue(objc_msgSend_lowercaseString(v19  )) ; 
                uint64_t v22 = local_68;
                objc_msgSend_setObject_forKeyedSubscript(v22  ); 
                objc_release(v21) ;
                if (v8 != 0) goto L_;
            }
        L_:
            objc_release(v19) ;
            objc_release(v14) ;
            v2 = v2 - 1;
            v4 = v8;
        }
    } while (v2 != 0);
    objc_release(v1) ;
    return objc_release(local_68) ; 
    while (true) {
    L_:
        uint64_t v23 = v8 - 1;
        uint64_t v24 = objc_msgSend_characterAtIndex(v1  ); 
        if ((uint32_t)v24 != 0x22 && (uint32_t)v24 != 0x2c) {
            if ((uint32_t)v24 > 0x7f) {
                if ((uint32_t)__maskrune(v24, 0x4000)  == 0) break;
            } else if ((*(uint32_t*)(v3 + ((uint64_t)(uint32_t)v24 << 2) + 0x3c) & 0x4000) == 0) {
                break;
            }
        }
        if (v8 == 1) {
            v8 = v23;
            break;
        }
        v8 = v23;
    }
    goto L_;
}
