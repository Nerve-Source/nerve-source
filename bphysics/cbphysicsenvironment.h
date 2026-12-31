////////////////////////////////////////////////////////////////////
//  COPYRIGHT (C) 2026 SAMUEL ZORMEISTER, ALL RIGHTS RESERVED.
//
//  Redistribution and use in source and binary forms, with or without modification, 
//  are permitted provided that the following conditions are met:
//
//  1. Redistributions of source code must retain the above copyright notice, this list of conditions and the following disclaimer.
//
//  2. Redistributions in binary form must reproduce the above copyright notice, this list of conditions and 
//     the following disclaimer in the documentation and/or other materials provided with the distribution.
//
//  3. Neither the name of the copyright holder nor the names of its contributors may be used to 
//     endorse or promote products derived from this software without specific prior written permission.
//
//  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS “AS IS” AND ANY EXPRESS OR IMPLIED WARRANTIES,
//  INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
//  IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
//  (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
//  HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
//  ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
////////////////////////////////////////////////////////////////////

#ifndef CBPHYSICSENVIRONMENT_H
#define CBPHYSICSENVIRONMENT_H

#include "bphysics.h"
#include "cbphysicsobject.h"
#include "tier0/threadtools.h"

/// [samuelfzormeister]: should subclass CThread to provide multi-threaded sim.

/// [samuelfzormeister]
class CBPhysicsSolverThread : public CThread {
    /// [samuelfzormeister]: todo: this.
};

class CBPhysicsEnvironment : public IPhysicsEnvironment {
    CBPhysicsEnvironment();

public:

  void SetDebugOverlay(CreateInterfaceFn debugOverlayFactory) override;
  IVPhysicsDebugOverlay *GetDebugOverlay() override;

  void SetGravity(const Vector &gravityVector) override;
  void GetGravity(Vector *pGravityVector) const override;

  void SetAirDensity(float density) override;
  float GetAirDensity() const override;

  IPhysicsObject *CreatePolyObject(const CPhysCollide *pCollisionModel,
                                   int materialIndex, const Vector &position,
                                   const QAngle &angles,
                                   objectparams_t *pParams) override;

  IPhysicsObject *CreatePolyObjectStatic(const CPhysCollide *pCollisionModel,
                                         int materialIndex,
                                         const Vector &position,
                                         const QAngle &angles,
                                         objectparams_t *pParams) override;

  IPhysicsObject *CreateSphereObject(float radius, int materialIndex,
                                     const Vector &position,
                                     const QAngle &angles,
                                     objectparams_t *pParams,
                                     bool isStatic) override;

  void DestroyObject(IPhysicsObject *) override;

  IPhysicsFluidController *
  CreateFluidController(IPhysicsObject *pFluidObject,
                        fluidparams_t *pParams) override;

  void DestroyFluidController(IPhysicsFluidController *) override;

  IPhysicsSpring *CreateSpring(IPhysicsObject *pObjectStart,
                               IPhysicsObject *pObjectEnd,
                               springparams_t *pParams) override;

  void DestroySpring(IPhysicsSpring *) override;

  IPhysicsConstraint *
  CreateRagdollConstraint(IPhysicsObject *pReferenceObject,
                          IPhysicsObject *pAttachedObject,
                          IPhysicsConstraintGroup *pGroup,
                          const constraint_ragdollparams_t &ragdoll) override;

  IPhysicsConstraint *
  CreateHingeConstraint(IPhysicsObject *pReferenceObject,
                        IPhysicsObject *pAttachedObject,
                        IPhysicsConstraintGroup *pGroup,
                        const constraint_hingeparams_t &hinge) override;
  IPhysicsConstraint *
  CreateFixedConstraint(IPhysicsObject *pReferenceObject,
                        IPhysicsObject *pAttachedObject,
                        IPhysicsConstraintGroup *pGroup,
                        const constraint_fixedparams_t &fixed) override;

  IPhysicsConstraint *
  CreateSlidingConstraint(IPhysicsObject *pReferenceObject,
                          IPhysicsObject *pAttachedObject,
                          IPhysicsConstraintGroup *pGroup,
                          const constraint_slidingparams_t &sliding) override;

  IPhysicsConstraint *CreateBallsocketConstraint(
      IPhysicsObject *pReferenceObject, IPhysicsObject *pAttachedObject,
      IPhysicsConstraintGroup *pGroup,
      const constraint_ballsocketparams_t &ballsocket) override;

  IPhysicsConstraint *
  CreatePulleyConstraint(IPhysicsObject *pReferenceObject,
                         IPhysicsObject *pAttachedObject,
                         IPhysicsConstraintGroup *pGroup,
                         const constraint_pulleyparams_t &pulley) override;

  IPhysicsConstraint *
  CreateLengthConstraint(IPhysicsObject *pReferenceObject,
                         IPhysicsObject *pAttachedObject,
                         IPhysicsConstraintGroup *pGroup,
                         const constraint_lengthparams_t &length) override;

  void DestroyConstraint(IPhysicsConstraint *) override;

  IPhysicsConstraintGroup *
  CreateConstraintGroup(const constraint_groupparams_t &groupParams) override;

  void DestroyConstraintGroup(IPhysicsConstraintGroup *pGroup) override;

  IPhysicsShadowController *
  CreateShadowController(IPhysicsObject *pObject, bool allowTranslation,
                         bool allowRotation) override;

  void DestroyShadowController(IPhysicsShadowController *) override;

  IPhysicsPlayerController *
  CreatePlayerController(IPhysicsObject *pObject) override;

  void DestroyPlayerController(IPhysicsPlayerController *) override;

  IPhysicsMotionController *
  CreateMotionController(IMotionEvent *pHandler) override;

  void DestroyMotionController(IPhysicsMotionController *pController) override;

  IPhysicsVehicleController *CreateVehicleController(
      IPhysicsObject *pVehicleBodyObject, const vehicleparams_t &params,
      unsigned int nVehicleType, IPhysicsGameTrace *pGameTrace) override;

  void DestroyVehicleController(IPhysicsVehicleController *) override;

  void SetCollisionSolver(IPhysicsCollisionSolver *pSolver) override;

  void Simulate(float deltaTime) override;

  bool IsInSimulation() const override;

  float GetSimulationTimestep() const override;

  void SetSimulationTimestep(float timestep) override;

  float GetSimulationTime() const override;

  void ResetSimulationClock() override;

  float GetNextFrameTime() const override;

  void
  SetCollisionEventHandler(IPhysicsCollisionEvent *pCollisionEvents) override;

  void SetObjectEventHandler(IPhysicsObjectEvent *pObjectEvents) override;

  void SetConstraintEventHandler(
      IPhysicsConstraintEvent *pConstraintEvents) override;

  void SetQuickDelete(bool bQuick) override;

  int GetActiveObjectCount() const override;

  void GetActiveObjects(IPhysicsObject **pOutputObjectList) const override;

  const IPhysicsObject **GetObjectList(int *pOutputObjectCount) const override;

  bool TransferObject(IPhysicsObject *pObject,
                      IPhysicsEnvironment *pDestinationEnvironment) override;

  void CleanupDeleteList() override;

  void EnableDeleteQueue(bool enable) override;

  bool Save(const physsaveparams_t &params) override;

  void PreRestore(const physprerestoreparams_t &params) override;

  bool Restore(const physrestoreparams_t &params) override;

  void PostRestore() override;

  bool IsCollisionModelUsed(CPhysCollide *pCollide) const override;

  void TraceRay(const Ray_t &ray, unsigned int fMask,
                IPhysicsTraceFilter *pTraceFilter, trace_t *pTrace) override;

  void SweepCollideable(const CPhysCollide *pCollide, const Vector &vecAbsStart,
                        const Vector &vecAbsEnd, const QAngle &vecAngles,
                        unsigned int fMask, IPhysicsTraceFilter *pTraceFilter,
                        trace_t *pTrace) override;

  void
  GetPerformanceSettings(physics_performanceparams_t *pOutput) const override;

  void SetPerformanceSettings(
      const physics_performanceparams_t *pSettings) override;

  void ReadStats(physics_stats_t *pOutput) override;

  void ClearStats() override;

  unsigned int GetObjectSerializeSize(IPhysicsObject *pObject) const override;

  void SerializeObjectToBuffer(IPhysicsObject *pObject, unsigned char *pBuffer,
                               unsigned int bufferSize) override;

  IPhysicsObject *UnserializeObjectFromBuffer(void *pGameData,
                                              unsigned char *pBuffer,
                                              unsigned int bufferSize,
                                              bool enableCollisions) override;

  void EnableConstraintNotify(bool bEnable) override;

  void DebugCheckContacts() override;

  void SetAlternateGravity(const Vector &gravityVector) override;

  void GetAlternateGravity(Vector *pGravityVector) const override;

  float GetDeltaFrameTime(int maxTicks) const override;

  void ForceObjectsToSleep(IPhysicsObject **pList, int listCount) override;

  void SetPredicted(bool bPredicted) override;

  bool IsPredicted() override;

  void SetPredictionCommandNum(int iCommandNum) override;

  int GetPredictionCommandNum() override;

  void DoneReferencingPreviousCommands(int iCommandNum) override;

  void RestorePredictedSimulation() override;

  void DestroyCollideOnDeadObjectFlush(CPhysCollide *) override;

private:
    CUtlVector<CBPhysicsObject> m_Objects;

    b3WorldId m_b3World;

    bool m_bConstraintNotify;
};

#endif 
