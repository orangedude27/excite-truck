// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern void *boatModelList[];
extern void MRModel_ReleaseModel(void *);
extern char sBoatValFile[];
extern char sBoatsKey;
extern char sBoatKeyFmt;
extern char sModelKey;
extern char sPtKey;
extern float lbl_80564E90;
extern float lbl_80564E94;
extern void *getQuietValueFile(void *);
extern void releaseValueFile(void *);
extern void boundedSprintf(void *, int, void *, ...);
extern int mrModelCreateFromPath(int, int, int);
extern float randFloatInRange(int, float, float);
#pragma scheduling 603
#pragma cplusplus on
/* Load the boats from the "_boat.val" value file: for every "boat%d" entry of the
 * "boats" category, create its model and record its "pt" position plus a random
 * heading into the boatModelList table. */
extern "C" void loadBoatModels(void) {
    struct Vec3 { float x, y, z; };
    struct BoatModel {
        int modelId;
        float position[3];
        float angle;
    };
    struct Manager { virtual void **get(void *); };
    struct Iterator {
        virtual void *m0(); virtual void *m1(); virtual void *m2(); virtual void *m3();
        virtual void *m4(); virtual void *m5(); virtual void *m6(); virtual void *m7();
        virtual void *m8(); virtual void *m9(); virtual void *m10(); virtual void *m11();
        virtual void *m12(); virtual void *m13(); virtual void *m14(); virtual void *m15();
        virtual void *m16(); virtual void *m17(); virtual void *m18(); virtual void *m19();
        virtual void *m20(); virtual void **find(char *);
    };
    struct Entry {
        virtual void *m0(); virtual void *m1(); virtual void *m2();
        virtual void *create(void *, int, void *);
        virtual void *m4(); virtual void *m5(); virtual void *m6(); virtual void *m7();
        virtual void *m8(); virtual void *m9(); virtual void *m10();
        virtual Vec3 getVector(void *);
    };
    char query[0x20];
    int boatIndex;
    struct BoatModel *record;
    void **manager;
    void **iterator;
    int index;
    void **entry;

    *(int *)((char *)boatModelList + 4) = 0;
    manager = (void **)getQuietValueFile(sBoatValFile);
    if (manager != 0) {
        iterator = ((Manager *)manager)->get((void *)&sBoatsKey);
        index = 0;
        boundedSprintf(query, 0x20, (void *)&sBoatKeyFmt, index++);
        entry = ((Iterator *)iterator)->find(query);
        while (entry != 0) {
            boatIndex = *(int *)((char *)boatModelList + 4);
            *(int *)((char *)boatModelList + 4) = boatIndex + 1;
            record = (struct BoatModel *)((char *)*(void **)boatModelList + boatIndex * 0x14);
            record->modelId = mrModelCreateFromPath(
                (int)((Entry *)entry)->create((void *)&sModelKey, boatIndex, *(void **)boatModelList),
                0, 0);
            *(Vec3 *)record->position = ((Entry *)entry)->getVector((void *)&sPtKey);
            record->angle = randFloatInRange(0, 0.0f, 10.0f);
            boundedSprintf(query, 0x20, (void *)&sBoatKeyFmt, index++);
            entry = ((Iterator *)iterator)->find(query);
        }
        releaseValueFile(manager);
    }
}
#pragma cplusplus reset
#pragma scheduling on

/* mrModelUnload every boat model the loader put on the list, then empty the list. */
/* Releases every boat model the loader put on the stage list, then empties the list. */ void destroyBoatModels(void) {
    struct BoatModel {
        int modelId;        /* handle mrModelUnload releases */
        float position[3];  /* where the boat sits on the stage */
        float angle;        /* its heading, spun by animateBoatModels */
    };
    struct BoatModelList {
        struct BoatModel *models; /* 32 records, inline behind this header */
        int count;
        int capacity;
    };
    #define boatModels    ((struct BoatModelList *)boatModelList)

    int index = 0;
    while (index < boatModels->count) {
        MRModel_ReleaseModel((void *)boatModels->models[index].modelId);
        index++;
    }
    boatModels->count = 0;

    #undef boatModels
}

extern double sin(float);
extern void buildEulerRotationMatrix(void *, float *);
extern void mat33Mul(void *, void *, void *);
extern void MRModel_SetInstanceTransform(int, float *, float, float, float, float, float);
extern float sCurrentGameTime;
#pragma push
#pragma cplusplus on
#pragma processor 750
/* Animate every boat: spin its heading with game time, bob it vertically, and push the
 * resulting rotation matrix plus position to its MRModel instance. */
extern "C" void animateBoatModels(void) {
    struct Vec3 {
        float x, y, z;
        void add(const Vec3 &o) {
            x += o.x;
            y += o.y;
            z += o.z;
        }
    };
    struct BoatModel {
        int modelId;
        Vec3 pos;
        float angle;
        BoatModel(const BoatModel &o) {
            modelId = o.modelId;
            pos = o.pos;
            angle = o.angle;
        }
    };
    struct BoatModelList {
        BoatModel *models;
        int count;
        int capacity;
    };
    struct Mat34 {
        float m[9];
        Vec3 pos;
    };

    #define boatModels ((BoatModelList *)boatModelList)
    int index = 0;
    if (boatModels->count <= 0) {
        return;
    }
    while (index < boatModels->count) {
        BoatModel boat = boatModels->models[index];
        Mat34 mat;
        float rotMat[9];
        Vec3 rot;
        Vec3 lift;
        float bobSin;
        float t;
        float roll;

        mat.m[0] = 1.0f;
        mat.m[1] = 0.0f;
        mat.m[2] = 0.0f;
        mat.m[3] = 0.0f;
        mat.m[4] = 1.0f;
        mat.m[5] = 0.0f;
        mat.m[6] = 0.0f;
        mat.m[7] = 0.0f;
        mat.m[8] = 1.0f;
        mat.pos.x = 0.0f;
        mat.pos.y = 0.0f;
        mat.pos.z = 0.0f;

        /* the boat's heading plus game time drives both the bob and the roll */
        bobSin = (float)sin(3.1415927f * (boat.angle + sCurrentGameTime));
        t = sCurrentGameTime;
        roll = 0.017453292f * (6.0f * (float)sin(0.5f * (3.1415927f * (boat.angle + t))));
        rot.y = 0.0f;
        rot.x = roll;
        rot.z = roll;

        buildEulerRotationMatrix(rotMat, &rot.x);
        mat33Mul(mat.m, rotMat, mat.m);

        mat.pos.add(boat.pos);
        lift.x = 0.0f;
        lift.y = 0.5f + 0.6f * bobSin;
        lift.z = 0.0f;
        mat.pos.add(lift);

        ((void (*)(int, float *))MRModel_SetInstanceTransform)(boat.modelId, mat.m);
        index++;
    }
    #undef boatModels
}
#pragma pop
