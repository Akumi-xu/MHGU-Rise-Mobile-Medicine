/* In GU a drawn SnS holds its blade at joint 8, and keeps the shield
 * on the other forearm at 11. The unarmed Sunbreak clip raises joint 8.
 * Reflect the upper body in the hunter's sagittal plane while leaving
 * both feet, the facing and the sockets untouched. */
static U native_use_ticks(U action,U motion){
    if(action==15&&motion==513)return 77;    /* Paintball */
    if(action==86&&motion==528)return 179;   /* Steak */
    if(action==88&&motion==544)return 109;   /* Large barrel */
    return 0;
}
static Vec mirror_arm(Vec q){
    q.v[1]=-q.v[1];
    q.v[2]=-q.v[2];
    return q;
}
static void sword_item(U a,Pose *pose){
    Vec *q=pose->track;
    Vec pelvis=q[0];
    Vec chest=mirror_arm(compose(pelvis,q[2]));
    for(U i=0;i<3;i++)pelvis.v[i]=-pelvis.v[i];
    q[2]=compose(pelvis,chest);
    for(U i=3;i<=5;i++)q[i]=mirror_arm(q[i]);
    /* Keep the sword low during both the swallow and the face wipe.
     * The left wrist never follows an empty-hand key to the helmet. */
    float t=H(a,0x1410)>=50?.32f:.11f;
    float f=R(a,0x500)*.60f;
    if(!(f>=0.f&&f<=128.f))f=0.f;
    while(f>=sns_carry.end)f-=sns_carry.end;
    for(U i=6;i<10;i++){
        q[i+4]=mirror_arm(q[i]);
        q[i]=mix(at(&sns_carry,0.f,i),at(&sns_carry,f,i),t,true);
    }
}
