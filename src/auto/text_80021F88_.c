// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int Block_subBlock(void*, unsigned int, int*);
int allocFromExistingBlocks(void** arg0, unsigned int arg1, int* arg2) {
    void* node; int result;
    arg1=(arg1+15)&~7; if(arg1<0x50)arg1=0x50; *arg2=0; node=*arg0;
    if(!node)return 0;
    for(;;) {
        if(arg1<=*(unsigned int*)((char*)node+8)) {
            result=Block_subBlock(node,arg1,0);
            if(result){*arg0=node;break;}
        }
        if(*(unsigned int*)((char*)node+8)>8 && *(unsigned int*)arg2<*(unsigned int*)((char*)node+8)-8) *(unsigned int*)arg2=*(unsigned int*)((char*)node+8)-8;
        node=*(void**)((char*)node+4); if(node==*arg0)return 0;
    }
    return result+8;
}
