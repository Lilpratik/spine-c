#include <iostream>
#include <spine/spine.h>

using namespace std;

int main() {
    // Load atlas
    spAtlas* atlas =
        spAtlas_createFromFile("../data/spineboy-pro.atlas", nullptr);

    if (!atlas) {
        cout << "Atlas load failed\n";
        return 1;
    }

    // Load skeleton
    spSkeletonJson* json = spSkeletonJson_create(atlas);
    json->scale = 1.0f;

    spSkeletonData* skeletonData =
        spSkeletonJson_readSkeletonDataFile(
            json, "../data/spineboy-pro.json");

    if (!skeletonData) {
        cout << "Skeleton load failed: "
             << json->error << endl;
        return 1;
    }

    // Create skeleton
    spSkeleton* skeleton = spSkeleton_create(skeletonData);
    spSkeleton_setToSetupPose(skeleton);
    spSkeleton_updateWorldTransform(skeleton, SP_PHYSICS_NONE);

    // Animation state
    spAnimationStateData* stateData =
        spAnimationStateData_create(skeletonData);

    spAnimationState* state =
        spAnimationState_create(stateData);

    // Find animation (NEW API)
    spAnimation* anim =
        spSkeletonData_findAnimation(skeletonData, "idle");

    if (!anim) {
        cout << "Animation 'idle' not found\n";
        return 1;
    }

    spAnimationState_setAnimation(state, 0, anim, 1);

    float delta = 1.0f / 60.0f;

    for (int i = 0; i < 120; i++) {
        spAnimationState_update(state, delta);
        spAnimationState_apply(state, skeleton);
        spSkeleton_updateWorldTransform(skeleton, SP_PHYSICS_NONE);

        spBone* root = skeleton->bones[0];
        cout << "X: " << root->worldX
             << " Y: " << root->worldY << endl;
    }

    // Cleanup
    spAnimationState_dispose(state);
    spAnimationStateData_dispose(stateData);
    spSkeleton_dispose(skeleton);
    spSkeletonData_dispose(skeletonData);
    spSkeletonJson_dispose(json);
    spAtlas_dispose(atlas);

    return 0;
}
