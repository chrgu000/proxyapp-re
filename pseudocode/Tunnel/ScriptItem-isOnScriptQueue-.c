uint64_t _ScriptItem_isOnScriptQueue() {
    extern uint64_t global;
    uint64_t v1 = global;
    return dispatch_get_specific(v1)  == v1;
}
