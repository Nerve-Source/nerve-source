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

#ifndef CBPHYSICSOBJECT_H
#define CBPHYSICSOBJECT_H

#include "bphysics.h"

class CBPhysicsObject : public IPhysicsObject
{
public:
  bool IsStatic() const override;

  bool IsAsleep() const override;

  bool IsTrigger() const override;

  bool IsFluid() const override;

  bool IsHinged() const override;

  bool IsCollisionEnabled() const override;

  bool IsGravityEnabled() const override;

  bool IsDragEnabled() const override;

  bool IsMotionEnabled() const override;

  bool IsMoveable() const override;

  bool IsAttachedToConstraint(bool bExternalOnly) const override;

  void EnableCollisions(bool enable) override;

  void EnableGravity(bool enable) override;

  void EnableDrag(bool enable) override;

  void EnableMotion(bool enable) override;

  void SetGameData(void *pGameData) override;

  void *GetGameData() const override;

  void SetGameFlags(unsigned short userFlags) override;

  unsigned short GetGameFlags() const override;

  void SetGameIndex(unsigned short gameIndex) override;

  unsigned short GetGameIndex() const override;

  void SetCallbackFlags(unsigned short callbackflags) override;

  unsigned short GetCallbackFlags() const override;

  void Wake() override;

  void Sleep() override;

  void RecheckCollisionFilter() override;

  void RecheckContactPoints(bool bSearchForNewContacts = false) override;

  void SetMass(float mass) override;

  float GetMass() const override;

  float GetInvMass() const override;

  Vector GetInertia() const override;

  Vector GetInvInertia() const override;

  void SetInertia(const Vector &inertia) override;

  void SetDamping(const float *speed, const float *rot) override;

  void GetDamping(float *speed, float *rot) const override;

  void SetDragCoefficient(float *pDrag, float *pAngularDrag) override;

  void SetBuoyancyRatio(float ratio) override;

  int GetMaterialIndex() const override;

  void SetMaterialIndex(int materialIndex) override;

  unsigned int GetContents() const override;

  void SetContents(unsigned int contents) override;

  float GetSphereRadius() const override;

  void SetSphereRadius(float radius) override;

  float GetEnergy() const override;

  Vector GetMassCenterLocalSpace() const override;

  void SetPosition(const Vector &worldPosition, const QAngle &angles,
                   bool isTeleport) override;

  void SetPositionMatrix(const matrix3x4_t &matrix, bool isTeleport) override;

  void GetPosition(Vector *worldPosition, QAngle *angles) const override;

  void GetPositionMatrix(matrix3x4_t *positionMatrix) const override;

  void SetVelocity(const Vector *velocity,
                   const AngularImpulse *angularVelocity) override;

  void
  SetVelocityInstantaneous(const Vector *velocity,
                           const AngularImpulse *angularVelocity) override;

  void GetVelocity(Vector *velocity,
                   AngularImpulse *angularVelocity) const override;

  void AddVelocity(const Vector *velocity,
                   const AngularImpulse *angularVelocity) override;

  void GetVelocityAtPoint(const Vector &worldPosition,
                          Vector *pVelocity) const override;

  void GetImplicitVelocity(Vector *velocity,
                           AngularImpulse *angularVelocity) const override ;

  void LocalToWorld(Vector *worldPosition,
                    const Vector &localPosition) const override;

  void WorldToLocal(Vector *localPosition,
                    const Vector &worldPosition) const override;

  void LocalToWorldVector(Vector *worldVector,
                          const Vector &localVector) const override;

  void WorldToLocalVector(Vector *localVector,
                          const Vector &worldVector) const override;

  void ApplyForceCenter(const Vector &forceVector) override;

  void ApplyForceOffset(const Vector &forceVector,
                        const Vector &worldPosition) override;

  void ApplyTorqueCenter(const AngularImpulse &torque) override;

  void CalculateForceOffset(const Vector &forceVector,
                            const Vector &worldPosition, Vector *centerForce,
                            AngularImpulse *centerTorque) const override;

  void CalculateVelocityOffset(
      const Vector &forceVector, const Vector &worldPosition,
      Vector *centerVelocity,
      AngularImpulse *centerAngularVelocity) const override;

  float CalculateLinearDrag(const Vector &unitDirection) const override;

  float
  CalculateAngularDrag(const Vector &objectSpaceRotationAxis) const override;

  bool GetContactPoint(Vector *contactPoint,
                       IPhysicsObject **contactObject) const override;

  void SetShadow(float maxSpeed, float maxAngularSpeed,
                 bool allowPhysicsMovement,
                 bool allowPhysicsRotation) override;

  void UpdateShadow(const Vector &targetPosition, const QAngle &targetAngles,
                    bool tempDisableGravity, float timeOffset) override {
    // TODO: Implement this pure virtual method.
    static_assert(false, "Method `UpdateShadow` is not implemented.");
  }

  int GetShadowPosition(Vector *position, QAngle *angles) const override {
    // TODO: Implement this pure virtual method.
    static_assert(false, "Method `GetShadowPosition` is not implemented.");
  }

  IPhysicsShadowController *GetShadowController() const override;

  void RemoveShadowController() override;

  float ComputeShadowControl(const hlshadowcontrol_params_t &params,
                             float secondsToArrival, float dt) override;

  const CPhysCollide *GetCollide() const override;

  const char *GetName() const override;

  void BecomeTrigger() override;

  void RemoveTrigger() override;

  void BecomeHinged(int localAxis) override;

  void RemoveHinged() override;

  IPhysicsFrictionSnapshot *CreateFrictionSnapshot() override;

  void DestroyFrictionSnapshot(IPhysicsFrictionSnapshot *pSnapshot) override;

  void OutputDebugInfo() const override;

  void SetUseAlternateGravity(bool bSet) override;

  void SetCollisionHints(uint32 collisionHints) override;

  uint32 GetCollisionHints() const override;

  IPredictedPhysicsObject *GetPredictedInterface() const override;

    void SyncWith(IPhysicsObject *pOther) override;

    CBPhysicsObject(b3ShapeId shapeID);

protected:
    b3ShapeId m_sShapeID;
};

#endif 
