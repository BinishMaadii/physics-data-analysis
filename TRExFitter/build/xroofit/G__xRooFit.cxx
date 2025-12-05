// Do NOT change. Changes will be lost next time file is generated

#define R__DICTIONARY_FILENAME G__xRooFit
#define R__NO_DEPRECATION

/*******************************************************************/
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#define G__DICTIONARY
#include "ROOT/RConfig.hxx"
#include "TClass.h"
#include "TDictAttributeMap.h"
#include "TInterpreter.h"
#include "TROOT.h"
#include "TBuffer.h"
#include "TMemberInspector.h"
#include "TInterpreter.h"
#include "TVirtualMutex.h"
#include "TError.h"

#ifndef G__ROOT
#define G__ROOT
#endif

#include "RtypesImp.h"
#include "TIsAProxy.h"
#include "TFileMergeInfo.h"
#include <algorithm>
#include "TCollectionProxyInfo.h"
/*******************************************************************/

#include "TDataMember.h"

// Header files passed as explicit arguments
#include "xRooFit/Config.h"
#include "xRooFit/xRooBrowser.h"
#include "xRooFit/xRooFit.h"
#include "xRooFit/xRooHypoSpace.h"
#include "xRooFit/xRooNLLVar.h"
#include "xRooFit/xRooNode.h"

// Header files passed via #pragma extra_include

// The generated code does not explicitly qualify STL entities
namespace std {} using namespace std;

namespace ROOT {
   static void *new_xRooBrowser(void *p = nullptr);
   static void *newArray_xRooBrowser(Long_t size, void *p);
   static void delete_xRooBrowser(void *p);
   static void deleteArray_xRooBrowser(void *p);
   static void destruct_xRooBrowser(void *p);

   // Function generating the singleton type initializer
   static TGenericClassInfo *GenerateInitInstanceLocal(const ::xRooBrowser*)
   {
      ::xRooBrowser *ptr = nullptr;
      static ::TVirtualIsAProxy* isa_proxy = new ::TInstrumentedIsAProxy< ::xRooBrowser >(nullptr);
      static ::ROOT::TGenericClassInfo 
         instance("xRooBrowser", ::xRooBrowser::Class_Version(), "xRooFit/xRooBrowser.h", 30,
                  typeid(::xRooBrowser), ::ROOT::Internal::DefineBehavior(ptr, ptr),
                  &::xRooBrowser::Dictionary, isa_proxy, 4,
                  sizeof(::xRooBrowser) );
      instance.SetNew(&new_xRooBrowser);
      instance.SetNewArray(&newArray_xRooBrowser);
      instance.SetDelete(&delete_xRooBrowser);
      instance.SetDeleteArray(&deleteArray_xRooBrowser);
      instance.SetDestructor(&destruct_xRooBrowser);
      return &instance;
   }
   TGenericClassInfo *GenerateInitInstance(const ::xRooBrowser*)
   {
      return GenerateInitInstanceLocal(static_cast<::xRooBrowser*>(nullptr));
   }
   // Static variable to force the class initialization
   static ::ROOT::TGenericClassInfo *_R__UNIQUE_DICT_(Init) = GenerateInitInstanceLocal(static_cast<const ::xRooBrowser*>(nullptr)); R__UseDummy(_R__UNIQUE_DICT_(Init));
} // end of namespace ROOT

namespace ROOT {
   static TClass *xRooFit_Dictionary();
   static void xRooFit_TClassManip(TClass*);
   static void *new_xRooFit(void *p = nullptr);
   static void *newArray_xRooFit(Long_t size, void *p);
   static void delete_xRooFit(void *p);
   static void deleteArray_xRooFit(void *p);
   static void destruct_xRooFit(void *p);

   // Function generating the singleton type initializer
   static TGenericClassInfo *GenerateInitInstanceLocal(const ::xRooFit*)
   {
      ::xRooFit *ptr = nullptr;
      static ::TVirtualIsAProxy* isa_proxy = new ::TIsAProxy(typeid(::xRooFit));
      static ::ROOT::TGenericClassInfo 
         instance("xRooFit", "xRooFit/xRooFit.h", 59,
                  typeid(::xRooFit), ::ROOT::Internal::DefineBehavior(ptr, ptr),
                  &xRooFit_Dictionary, isa_proxy, 4,
                  sizeof(::xRooFit) );
      instance.SetNew(&new_xRooFit);
      instance.SetNewArray(&newArray_xRooFit);
      instance.SetDelete(&delete_xRooFit);
      instance.SetDeleteArray(&deleteArray_xRooFit);
      instance.SetDestructor(&destruct_xRooFit);
      return &instance;
   }
   TGenericClassInfo *GenerateInitInstance(const ::xRooFit*)
   {
      return GenerateInitInstanceLocal(static_cast<::xRooFit*>(nullptr));
   }
   // Static variable to force the class initialization
   static ::ROOT::TGenericClassInfo *_R__UNIQUE_DICT_(Init) = GenerateInitInstanceLocal(static_cast<const ::xRooFit*>(nullptr)); R__UseDummy(_R__UNIQUE_DICT_(Init));

   // Dictionary for non-ClassDef classes
   static TClass *xRooFit_Dictionary() {
      TClass* theClass =::ROOT::GenerateInitInstanceLocal(static_cast<const ::xRooFit*>(nullptr))->GetClass();
      xRooFit_TClassManip(theClass);
   return theClass;
   }

   static void xRooFit_TClassManip(TClass* ){
   }

} // end of namespace ROOT

namespace ROOT {
   static void delete_xRooFitcLcLStoredFitResult(void *p);
   static void deleteArray_xRooFitcLcLStoredFitResult(void *p);
   static void destruct_xRooFitcLcLStoredFitResult(void *p);

   // Function generating the singleton type initializer
   static TGenericClassInfo *GenerateInitInstanceLocal(const ::xRooFit::StoredFitResult*)
   {
      ::xRooFit::StoredFitResult *ptr = nullptr;
      static ::TVirtualIsAProxy* isa_proxy = new ::TInstrumentedIsAProxy< ::xRooFit::StoredFitResult >(nullptr);
      static ::ROOT::TGenericClassInfo 
         instance("xRooFit::StoredFitResult", ::xRooFit::StoredFitResult::Class_Version(), "xRooFit/xRooFit.h", 115,
                  typeid(::xRooFit::StoredFitResult), ::ROOT::Internal::DefineBehavior(ptr, ptr),
                  &::xRooFit::StoredFitResult::Dictionary, isa_proxy, 4,
                  sizeof(::xRooFit::StoredFitResult) );
      instance.SetDelete(&delete_xRooFitcLcLStoredFitResult);
      instance.SetDeleteArray(&deleteArray_xRooFitcLcLStoredFitResult);
      instance.SetDestructor(&destruct_xRooFitcLcLStoredFitResult);
      return &instance;
   }
   TGenericClassInfo *GenerateInitInstance(const ::xRooFit::StoredFitResult*)
   {
      return GenerateInitInstanceLocal(static_cast<::xRooFit::StoredFitResult*>(nullptr));
   }
   // Static variable to force the class initialization
   static ::ROOT::TGenericClassInfo *_R__UNIQUE_DICT_(Init) = GenerateInitInstanceLocal(static_cast<const ::xRooFit::StoredFitResult*>(nullptr)); R__UseDummy(_R__UNIQUE_DICT_(Init));
} // end of namespace ROOT

namespace ROOT {
   static TClass *xRooNLLVar_Dictionary();
   static void xRooNLLVar_TClassManip(TClass*);
   static void delete_xRooNLLVar(void *p);
   static void deleteArray_xRooNLLVar(void *p);
   static void destruct_xRooNLLVar(void *p);

   // Function generating the singleton type initializer
   static TGenericClassInfo *GenerateInitInstanceLocal(const ::xRooNLLVar*)
   {
      ::xRooNLLVar *ptr = nullptr;
      static ::TVirtualIsAProxy* isa_proxy = new ::TIsAProxy(typeid(::xRooNLLVar));
      static ::ROOT::TGenericClassInfo 
         instance("xRooNLLVar", "xRooFit/xRooNLLVar.h", 58,
                  typeid(::xRooNLLVar), ::ROOT::Internal::DefineBehavior(ptr, ptr),
                  &xRooNLLVar_Dictionary, isa_proxy, 4,
                  sizeof(::xRooNLLVar) );
      instance.SetDelete(&delete_xRooNLLVar);
      instance.SetDeleteArray(&deleteArray_xRooNLLVar);
      instance.SetDestructor(&destruct_xRooNLLVar);
      return &instance;
   }
   TGenericClassInfo *GenerateInitInstance(const ::xRooNLLVar*)
   {
      return GenerateInitInstanceLocal(static_cast<::xRooNLLVar*>(nullptr));
   }
   // Static variable to force the class initialization
   static ::ROOT::TGenericClassInfo *_R__UNIQUE_DICT_(Init) = GenerateInitInstanceLocal(static_cast<const ::xRooNLLVar*>(nullptr)); R__UseDummy(_R__UNIQUE_DICT_(Init));

   // Dictionary for non-ClassDef classes
   static TClass *xRooNLLVar_Dictionary() {
      TClass* theClass =::ROOT::GenerateInitInstanceLocal(static_cast<const ::xRooNLLVar*>(nullptr))->GetClass();
      xRooNLLVar_TClassManip(theClass);
   return theClass;
   }

   static void xRooNLLVar_TClassManip(TClass* ){
   }

} // end of namespace ROOT

namespace ROOT {
   static void *new_xRooHypoSpace(void *p = nullptr);
   static void *newArray_xRooHypoSpace(Long_t size, void *p);
   static void delete_xRooHypoSpace(void *p);
   static void deleteArray_xRooHypoSpace(void *p);
   static void destruct_xRooHypoSpace(void *p);

   // Function generating the singleton type initializer
   static TGenericClassInfo *GenerateInitInstanceLocal(const ::xRooHypoSpace*)
   {
      ::xRooHypoSpace *ptr = nullptr;
      static ::TVirtualIsAProxy* isa_proxy = new ::TInstrumentedIsAProxy< ::xRooHypoSpace >(nullptr);
      static ::ROOT::TGenericClassInfo 
         instance("xRooHypoSpace", ::xRooHypoSpace::Class_Version(), "xRooFit/xRooHypoSpace.h", 27,
                  typeid(::xRooHypoSpace), ::ROOT::Internal::DefineBehavior(ptr, ptr),
                  &::xRooHypoSpace::Dictionary, isa_proxy, 4,
                  sizeof(::xRooHypoSpace) );
      instance.SetNew(&new_xRooHypoSpace);
      instance.SetNewArray(&newArray_xRooHypoSpace);
      instance.SetDelete(&delete_xRooHypoSpace);
      instance.SetDeleteArray(&deleteArray_xRooHypoSpace);
      instance.SetDestructor(&destruct_xRooHypoSpace);
      return &instance;
   }
   TGenericClassInfo *GenerateInitInstance(const ::xRooHypoSpace*)
   {
      return GenerateInitInstanceLocal(static_cast<::xRooHypoSpace*>(nullptr));
   }
   // Static variable to force the class initialization
   static ::ROOT::TGenericClassInfo *_R__UNIQUE_DICT_(Init) = GenerateInitInstanceLocal(static_cast<const ::xRooHypoSpace*>(nullptr)); R__UseDummy(_R__UNIQUE_DICT_(Init));
} // end of namespace ROOT

namespace ROOT {
   static void *new_xRooNode(void *p = nullptr);
   static void *newArray_xRooNode(Long_t size, void *p);
   static void delete_xRooNode(void *p);
   static void deleteArray_xRooNode(void *p);
   static void destruct_xRooNode(void *p);

   // Function generating the singleton type initializer
   static TGenericClassInfo *GenerateInitInstanceLocal(const ::xRooNode*)
   {
      ::xRooNode *ptr = nullptr;
      static ::TVirtualIsAProxy* isa_proxy = new ::TInstrumentedIsAProxy< ::xRooNode >(nullptr);
      static ::ROOT::TGenericClassInfo 
         instance("xRooNode", ::xRooNode::Class_Version(), "xRooFit/xRooNode.h", 52,
                  typeid(::xRooNode), ::ROOT::Internal::DefineBehavior(ptr, ptr),
                  &::xRooNode::Dictionary, isa_proxy, 4,
                  sizeof(::xRooNode) );
      instance.SetNew(&new_xRooNode);
      instance.SetNewArray(&newArray_xRooNode);
      instance.SetDelete(&delete_xRooNode);
      instance.SetDeleteArray(&deleteArray_xRooNode);
      instance.SetDestructor(&destruct_xRooNode);
      return &instance;
   }
   TGenericClassInfo *GenerateInitInstance(const ::xRooNode*)
   {
      return GenerateInitInstanceLocal(static_cast<::xRooNode*>(nullptr));
   }
   // Static variable to force the class initialization
   static ::ROOT::TGenericClassInfo *_R__UNIQUE_DICT_(Init) = GenerateInitInstanceLocal(static_cast<const ::xRooNode*>(nullptr)); R__UseDummy(_R__UNIQUE_DICT_(Init));
} // end of namespace ROOT

namespace ROOT {
   static void *new_xRooNodecLcLInteractiveObject(void *p = nullptr);
   static void *newArray_xRooNodecLcLInteractiveObject(Long_t size, void *p);
   static void delete_xRooNodecLcLInteractiveObject(void *p);
   static void deleteArray_xRooNodecLcLInteractiveObject(void *p);
   static void destruct_xRooNodecLcLInteractiveObject(void *p);

   // Function generating the singleton type initializer
   static TGenericClassInfo *GenerateInitInstanceLocal(const ::xRooNode::InteractiveObject*)
   {
      ::xRooNode::InteractiveObject *ptr = nullptr;
      static ::TVirtualIsAProxy* isa_proxy = new ::TInstrumentedIsAProxy< ::xRooNode::InteractiveObject >(nullptr);
      static ::ROOT::TGenericClassInfo 
         instance("xRooNode::InteractiveObject", ::xRooNode::InteractiveObject::Class_Version(), "xRooFit/xRooNode.h", 493,
                  typeid(::xRooNode::InteractiveObject), ::ROOT::Internal::DefineBehavior(ptr, ptr),
                  &::xRooNode::InteractiveObject::Dictionary, isa_proxy, 4,
                  sizeof(::xRooNode::InteractiveObject) );
      instance.SetNew(&new_xRooNodecLcLInteractiveObject);
      instance.SetNewArray(&newArray_xRooNodecLcLInteractiveObject);
      instance.SetDelete(&delete_xRooNodecLcLInteractiveObject);
      instance.SetDeleteArray(&deleteArray_xRooNodecLcLInteractiveObject);
      instance.SetDestructor(&destruct_xRooNodecLcLInteractiveObject);
      return &instance;
   }
   TGenericClassInfo *GenerateInitInstance(const ::xRooNode::InteractiveObject*)
   {
      return GenerateInitInstanceLocal(static_cast<::xRooNode::InteractiveObject*>(nullptr));
   }
   // Static variable to force the class initialization
   static ::ROOT::TGenericClassInfo *_R__UNIQUE_DICT_(Init) = GenerateInitInstanceLocal(static_cast<const ::xRooNode::InteractiveObject*>(nullptr)); R__UseDummy(_R__UNIQUE_DICT_(Init));
} // end of namespace ROOT

//______________________________________________________________________________
atomic_TClass_ptr xRooBrowser::fgIsA(nullptr);  // static to hold class pointer

//______________________________________________________________________________
const char *xRooBrowser::Class_Name()
{
   return "xRooBrowser";
}

//______________________________________________________________________________
const char *xRooBrowser::ImplFileName()
{
   return ::ROOT::GenerateInitInstanceLocal((const ::xRooBrowser*)nullptr)->GetImplFileName();
}

//______________________________________________________________________________
int xRooBrowser::ImplFileLine()
{
   return ::ROOT::GenerateInitInstanceLocal((const ::xRooBrowser*)nullptr)->GetImplFileLine();
}

//______________________________________________________________________________
TClass *xRooBrowser::Dictionary()
{
   fgIsA = ::ROOT::GenerateInitInstanceLocal((const ::xRooBrowser*)nullptr)->GetClass();
   return fgIsA;
}

//______________________________________________________________________________
TClass *xRooBrowser::Class()
{
   if (!fgIsA.load()) { R__LOCKGUARD(gInterpreterMutex); fgIsA = ::ROOT::GenerateInitInstanceLocal((const ::xRooBrowser*)nullptr)->GetClass(); }
   return fgIsA;
}

//______________________________________________________________________________
atomic_TClass_ptr xRooFit::StoredFitResult::fgIsA(nullptr);  // static to hold class pointer

//______________________________________________________________________________
const char *xRooFit::StoredFitResult::Class_Name()
{
   return "xRooFit::StoredFitResult";
}

//______________________________________________________________________________
const char *xRooFit::StoredFitResult::ImplFileName()
{
   return ::ROOT::GenerateInitInstanceLocal((const ::xRooFit::StoredFitResult*)nullptr)->GetImplFileName();
}

//______________________________________________________________________________
int xRooFit::StoredFitResult::ImplFileLine()
{
   return ::ROOT::GenerateInitInstanceLocal((const ::xRooFit::StoredFitResult*)nullptr)->GetImplFileLine();
}

//______________________________________________________________________________
TClass *xRooFit::StoredFitResult::Dictionary()
{
   fgIsA = ::ROOT::GenerateInitInstanceLocal((const ::xRooFit::StoredFitResult*)nullptr)->GetClass();
   return fgIsA;
}

//______________________________________________________________________________
TClass *xRooFit::StoredFitResult::Class()
{
   if (!fgIsA.load()) { R__LOCKGUARD(gInterpreterMutex); fgIsA = ::ROOT::GenerateInitInstanceLocal((const ::xRooFit::StoredFitResult*)nullptr)->GetClass(); }
   return fgIsA;
}

//______________________________________________________________________________
atomic_TClass_ptr xRooHypoSpace::fgIsA(nullptr);  // static to hold class pointer

//______________________________________________________________________________
const char *xRooHypoSpace::Class_Name()
{
   return "xRooHypoSpace";
}

//______________________________________________________________________________
const char *xRooHypoSpace::ImplFileName()
{
   return ::ROOT::GenerateInitInstanceLocal((const ::xRooHypoSpace*)nullptr)->GetImplFileName();
}

//______________________________________________________________________________
int xRooHypoSpace::ImplFileLine()
{
   return ::ROOT::GenerateInitInstanceLocal((const ::xRooHypoSpace*)nullptr)->GetImplFileLine();
}

//______________________________________________________________________________
TClass *xRooHypoSpace::Dictionary()
{
   fgIsA = ::ROOT::GenerateInitInstanceLocal((const ::xRooHypoSpace*)nullptr)->GetClass();
   return fgIsA;
}

//______________________________________________________________________________
TClass *xRooHypoSpace::Class()
{
   if (!fgIsA.load()) { R__LOCKGUARD(gInterpreterMutex); fgIsA = ::ROOT::GenerateInitInstanceLocal((const ::xRooHypoSpace*)nullptr)->GetClass(); }
   return fgIsA;
}

//______________________________________________________________________________
atomic_TClass_ptr xRooNode::fgIsA(nullptr);  // static to hold class pointer

//______________________________________________________________________________
const char *xRooNode::Class_Name()
{
   return "xRooNode";
}

//______________________________________________________________________________
const char *xRooNode::ImplFileName()
{
   return ::ROOT::GenerateInitInstanceLocal((const ::xRooNode*)nullptr)->GetImplFileName();
}

//______________________________________________________________________________
int xRooNode::ImplFileLine()
{
   return ::ROOT::GenerateInitInstanceLocal((const ::xRooNode*)nullptr)->GetImplFileLine();
}

//______________________________________________________________________________
TClass *xRooNode::Dictionary()
{
   fgIsA = ::ROOT::GenerateInitInstanceLocal((const ::xRooNode*)nullptr)->GetClass();
   return fgIsA;
}

//______________________________________________________________________________
TClass *xRooNode::Class()
{
   if (!fgIsA.load()) { R__LOCKGUARD(gInterpreterMutex); fgIsA = ::ROOT::GenerateInitInstanceLocal((const ::xRooNode*)nullptr)->GetClass(); }
   return fgIsA;
}

//______________________________________________________________________________
atomic_TClass_ptr xRooNode::InteractiveObject::fgIsA(nullptr);  // static to hold class pointer

//______________________________________________________________________________
const char *xRooNode::InteractiveObject::Class_Name()
{
   return "xRooNode::InteractiveObject";
}

//______________________________________________________________________________
const char *xRooNode::InteractiveObject::ImplFileName()
{
   return ::ROOT::GenerateInitInstanceLocal((const ::xRooNode::InteractiveObject*)nullptr)->GetImplFileName();
}

//______________________________________________________________________________
int xRooNode::InteractiveObject::ImplFileLine()
{
   return ::ROOT::GenerateInitInstanceLocal((const ::xRooNode::InteractiveObject*)nullptr)->GetImplFileLine();
}

//______________________________________________________________________________
TClass *xRooNode::InteractiveObject::Dictionary()
{
   fgIsA = ::ROOT::GenerateInitInstanceLocal((const ::xRooNode::InteractiveObject*)nullptr)->GetClass();
   return fgIsA;
}

//______________________________________________________________________________
TClass *xRooNode::InteractiveObject::Class()
{
   if (!fgIsA.load()) { R__LOCKGUARD(gInterpreterMutex); fgIsA = ::ROOT::GenerateInitInstanceLocal((const ::xRooNode::InteractiveObject*)nullptr)->GetClass(); }
   return fgIsA;
}

//______________________________________________________________________________
void xRooBrowser::Streamer(TBuffer &R__b)
{
   // Stream an object of class xRooBrowser.

   if (R__b.IsReading()) {
      R__b.ReadClassBuffer(xRooBrowser::Class(),this);
   } else {
      R__b.WriteClassBuffer(xRooBrowser::Class(),this);
   }
}

namespace ROOT {
   // Wrappers around operator new
   static void *new_xRooBrowser(void *p) {
      return  p ? new(p) ::xRooBrowser : new ::xRooBrowser;
   }
   static void *newArray_xRooBrowser(Long_t nElements, void *p) {
      return p ? new(p) ::xRooBrowser[nElements] : new ::xRooBrowser[nElements];
   }
   // Wrapper around operator delete
   static void delete_xRooBrowser(void *p) {
      delete (static_cast<::xRooBrowser*>(p));
   }
   static void deleteArray_xRooBrowser(void *p) {
      delete [] (static_cast<::xRooBrowser*>(p));
   }
   static void destruct_xRooBrowser(void *p) {
      typedef ::xRooBrowser current_t;
      (static_cast<current_t*>(p))->~current_t();
   }
} // end of namespace ROOT for class ::xRooBrowser

namespace ROOT {
   // Wrappers around operator new
   static void *new_xRooFit(void *p) {
      return  p ? new(p) ::xRooFit : new ::xRooFit;
   }
   static void *newArray_xRooFit(Long_t nElements, void *p) {
      return p ? new(p) ::xRooFit[nElements] : new ::xRooFit[nElements];
   }
   // Wrapper around operator delete
   static void delete_xRooFit(void *p) {
      delete (static_cast<::xRooFit*>(p));
   }
   static void deleteArray_xRooFit(void *p) {
      delete [] (static_cast<::xRooFit*>(p));
   }
   static void destruct_xRooFit(void *p) {
      typedef ::xRooFit current_t;
      (static_cast<current_t*>(p))->~current_t();
   }
} // end of namespace ROOT for class ::xRooFit

//______________________________________________________________________________
void xRooFit::StoredFitResult::Streamer(TBuffer &R__b)
{
   // Stream an object of class xRooFit::StoredFitResult.

   if (R__b.IsReading()) {
      R__b.ReadClassBuffer(xRooFit::StoredFitResult::Class(),this);
   } else {
      R__b.WriteClassBuffer(xRooFit::StoredFitResult::Class(),this);
   }
}

namespace ROOT {
   // Wrapper around operator delete
   static void delete_xRooFitcLcLStoredFitResult(void *p) {
      delete (static_cast<::xRooFit::StoredFitResult*>(p));
   }
   static void deleteArray_xRooFitcLcLStoredFitResult(void *p) {
      delete [] (static_cast<::xRooFit::StoredFitResult*>(p));
   }
   static void destruct_xRooFitcLcLStoredFitResult(void *p) {
      typedef ::xRooFit::StoredFitResult current_t;
      (static_cast<current_t*>(p))->~current_t();
   }
} // end of namespace ROOT for class ::xRooFit::StoredFitResult

namespace ROOT {
   // Wrapper around operator delete
   static void delete_xRooNLLVar(void *p) {
      delete (static_cast<::xRooNLLVar*>(p));
   }
   static void deleteArray_xRooNLLVar(void *p) {
      delete [] (static_cast<::xRooNLLVar*>(p));
   }
   static void destruct_xRooNLLVar(void *p) {
      typedef ::xRooNLLVar current_t;
      (static_cast<current_t*>(p))->~current_t();
   }
} // end of namespace ROOT for class ::xRooNLLVar

//______________________________________________________________________________
void xRooHypoSpace::Streamer(TBuffer &R__b)
{
   // Stream an object of class xRooHypoSpace.

   if (R__b.IsReading()) {
      R__b.ReadClassBuffer(xRooHypoSpace::Class(),this);
   } else {
      R__b.WriteClassBuffer(xRooHypoSpace::Class(),this);
   }
}

namespace ROOT {
   // Wrappers around operator new
   static void *new_xRooHypoSpace(void *p) {
      return  p ? new(p) ::xRooHypoSpace : new ::xRooHypoSpace;
   }
   static void *newArray_xRooHypoSpace(Long_t nElements, void *p) {
      return p ? new(p) ::xRooHypoSpace[nElements] : new ::xRooHypoSpace[nElements];
   }
   // Wrapper around operator delete
   static void delete_xRooHypoSpace(void *p) {
      delete (static_cast<::xRooHypoSpace*>(p));
   }
   static void deleteArray_xRooHypoSpace(void *p) {
      delete [] (static_cast<::xRooHypoSpace*>(p));
   }
   static void destruct_xRooHypoSpace(void *p) {
      typedef ::xRooHypoSpace current_t;
      (static_cast<current_t*>(p))->~current_t();
   }
} // end of namespace ROOT for class ::xRooHypoSpace

//______________________________________________________________________________
void xRooNode::Streamer(TBuffer &R__b)
{
   // Stream an object of class xRooNode.

   if (R__b.IsReading()) {
      R__b.ReadClassBuffer(xRooNode::Class(),this);
   } else {
      R__b.WriteClassBuffer(xRooNode::Class(),this);
   }
}

namespace ROOT {
   // Wrappers around operator new
   static void *new_xRooNode(void *p) {
      return  p ? new(p) ::xRooNode : new ::xRooNode;
   }
   static void *newArray_xRooNode(Long_t nElements, void *p) {
      return p ? new(p) ::xRooNode[nElements] : new ::xRooNode[nElements];
   }
   // Wrapper around operator delete
   static void delete_xRooNode(void *p) {
      delete (static_cast<::xRooNode*>(p));
   }
   static void deleteArray_xRooNode(void *p) {
      delete [] (static_cast<::xRooNode*>(p));
   }
   static void destruct_xRooNode(void *p) {
      typedef ::xRooNode current_t;
      (static_cast<current_t*>(p))->~current_t();
   }
} // end of namespace ROOT for class ::xRooNode

//______________________________________________________________________________
void xRooNode::InteractiveObject::Streamer(TBuffer &R__b)
{
   // Stream an object of class xRooNode::InteractiveObject.

   if (R__b.IsReading()) {
      R__b.ReadClassBuffer(xRooNode::InteractiveObject::Class(),this);
   } else {
      R__b.WriteClassBuffer(xRooNode::InteractiveObject::Class(),this);
   }
}

namespace ROOT {
   // Wrappers around operator new
   static void *new_xRooNodecLcLInteractiveObject(void *p) {
      return  p ? new(p) ::xRooNode::InteractiveObject : new ::xRooNode::InteractiveObject;
   }
   static void *newArray_xRooNodecLcLInteractiveObject(Long_t nElements, void *p) {
      return p ? new(p) ::xRooNode::InteractiveObject[nElements] : new ::xRooNode::InteractiveObject[nElements];
   }
   // Wrapper around operator delete
   static void delete_xRooNodecLcLInteractiveObject(void *p) {
      delete (static_cast<::xRooNode::InteractiveObject*>(p));
   }
   static void deleteArray_xRooNodecLcLInteractiveObject(void *p) {
      delete [] (static_cast<::xRooNode::InteractiveObject*>(p));
   }
   static void destruct_xRooNodecLcLInteractiveObject(void *p) {
      typedef ::xRooNode::InteractiveObject current_t;
      (static_cast<current_t*>(p))->~current_t();
   }
} // end of namespace ROOT for class ::xRooNode::InteractiveObject

namespace ROOT {
   static TClass *vectorlEshared_ptrlExRooNodegRsPgR_Dictionary();
   static void vectorlEshared_ptrlExRooNodegRsPgR_TClassManip(TClass*);
   static void *new_vectorlEshared_ptrlExRooNodegRsPgR(void *p = nullptr);
   static void *newArray_vectorlEshared_ptrlExRooNodegRsPgR(Long_t size, void *p);
   static void delete_vectorlEshared_ptrlExRooNodegRsPgR(void *p);
   static void deleteArray_vectorlEshared_ptrlExRooNodegRsPgR(void *p);
   static void destruct_vectorlEshared_ptrlExRooNodegRsPgR(void *p);

   // Function generating the singleton type initializer
   static TGenericClassInfo *GenerateInitInstanceLocal(const vector<shared_ptr<xRooNode> >*)
   {
      vector<shared_ptr<xRooNode> > *ptr = nullptr;
      static ::TVirtualIsAProxy* isa_proxy = new ::TIsAProxy(typeid(vector<shared_ptr<xRooNode> >));
      static ::ROOT::TGenericClassInfo 
         instance("vector<shared_ptr<xRooNode> >", -2, "vector", 423,
                  typeid(vector<shared_ptr<xRooNode> >), ::ROOT::Internal::DefineBehavior(ptr, ptr),
                  &vectorlEshared_ptrlExRooNodegRsPgR_Dictionary, isa_proxy, 0,
                  sizeof(vector<shared_ptr<xRooNode> >) );
      instance.SetNew(&new_vectorlEshared_ptrlExRooNodegRsPgR);
      instance.SetNewArray(&newArray_vectorlEshared_ptrlExRooNodegRsPgR);
      instance.SetDelete(&delete_vectorlEshared_ptrlExRooNodegRsPgR);
      instance.SetDeleteArray(&deleteArray_vectorlEshared_ptrlExRooNodegRsPgR);
      instance.SetDestructor(&destruct_vectorlEshared_ptrlExRooNodegRsPgR);
      instance.AdoptCollectionProxyInfo(TCollectionProxyInfo::Generate(TCollectionProxyInfo::Pushback< vector<shared_ptr<xRooNode> > >()));

      instance.AdoptAlternate(::ROOT::AddClassAlternate("vector<shared_ptr<xRooNode> >","std::vector<std::shared_ptr<xRooNode>, std::allocator<std::shared_ptr<xRooNode> > >"));
      return &instance;
   }
   // Static variable to force the class initialization
   static ::ROOT::TGenericClassInfo *_R__UNIQUE_DICT_(Init) = GenerateInitInstanceLocal(static_cast<const vector<shared_ptr<xRooNode> >*>(nullptr)); R__UseDummy(_R__UNIQUE_DICT_(Init));

   // Dictionary for non-ClassDef classes
   static TClass *vectorlEshared_ptrlExRooNodegRsPgR_Dictionary() {
      TClass* theClass =::ROOT::GenerateInitInstanceLocal(static_cast<const vector<shared_ptr<xRooNode> >*>(nullptr))->GetClass();
      vectorlEshared_ptrlExRooNodegRsPgR_TClassManip(theClass);
   return theClass;
   }

   static void vectorlEshared_ptrlExRooNodegRsPgR_TClassManip(TClass* ){
   }

} // end of namespace ROOT

namespace ROOT {
   // Wrappers around operator new
   static void *new_vectorlEshared_ptrlExRooNodegRsPgR(void *p) {
      return  p ? ::new(static_cast<::ROOT::Internal::TOperatorNewHelper*>(p)) vector<shared_ptr<xRooNode> > : new vector<shared_ptr<xRooNode> >;
   }
   static void *newArray_vectorlEshared_ptrlExRooNodegRsPgR(Long_t nElements, void *p) {
      return p ? ::new(static_cast<::ROOT::Internal::TOperatorNewHelper*>(p)) vector<shared_ptr<xRooNode> >[nElements] : new vector<shared_ptr<xRooNode> >[nElements];
   }
   // Wrapper around operator delete
   static void delete_vectorlEshared_ptrlExRooNodegRsPgR(void *p) {
      delete (static_cast<vector<shared_ptr<xRooNode> >*>(p));
   }
   static void deleteArray_vectorlEshared_ptrlExRooNodegRsPgR(void *p) {
      delete [] (static_cast<vector<shared_ptr<xRooNode> >*>(p));
   }
   static void destruct_vectorlEshared_ptrlExRooNodegRsPgR(void *p) {
      typedef vector<shared_ptr<xRooNode> > current_t;
      (static_cast<current_t*>(p))->~current_t();
   }
} // end of namespace ROOT for class vector<shared_ptr<xRooNode> >

namespace {
  void TriggerDictionaryInitialization_libxRooFit_Impl() {
    static const char* headers[] = {
"xRooFit/Config.h",
"xRooFit/xRooBrowser.h",
"xRooFit/xRooFit.h",
"xRooFit/xRooHypoSpace.h",
"xRooFit/xRooNLLVar.h",
"xRooFit/xRooNode.h",
nullptr
    };
    static const char* includePaths[] = {
"/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/xroofit",
"/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/yaml-cpp",
"/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/CommonSystSmoothingTool",
"/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/UnfoldingCode",
"/cvmfs/atlas.cern.ch/repo/sw/software/0.4/StatAnalysis/0.4.2/InstallArea/x86_64-el9-gcc13-opt/include",
"/cvmfs/atlas.cern.ch/repo/sw/software/0.4/StatAnalysis/0.4.2/InstallArea/x86_64-el9-gcc13-opt/include/",
"/nfs/morris_4/data/atlastop4/batool/CERN_lxplus_data/Trex-fitter/new_verion_Trex-fitter/TRExFitter/build/xroofit/",
nullptr
    };
    static const char* fwdDeclCode = R"DICTFWDDCLS(
#line 1 "libxRooFit dictionary forward declarations' payload"
#pragma clang diagnostic ignored "-Wkeyword-compat"
#pragma clang diagnostic ignored "-Wignored-attributes"
#pragma clang diagnostic ignored "-Wreturn-type-c-linkage"
extern int __Cling_AutoLoading_Map;
class __attribute__((annotate("$clingAutoload$xRooFit/xRooBrowser.h")))  xRooBrowser;
class __attribute__((annotate("$clingAutoload$xRooFit/xRooFit.h")))  xRooFit;
class __attribute__((annotate("$clingAutoload$xRooFit/xRooFit.h")))  xRooNLLVar;
class __attribute__((annotate("$clingAutoload$xRooFit/xRooFit.h")))  xRooHypoSpace;
class __attribute__((annotate("$clingAutoload$xRooFit/xRooFit.h")))  xRooNode;
)DICTFWDDCLS";
    static const char* payloadCode = R"DICTPAYLOAD(
#line 1 "libxRooFit dictionary payload"


#define _BACKWARD_BACKWARD_WARNING_H
// Inline headers
#include "xRooFit/Config.h"
#include "xRooFit/xRooBrowser.h"
#include "xRooFit/xRooFit.h"
#include "xRooFit/xRooHypoSpace.h"
#include "xRooFit/xRooNLLVar.h"
#include "xRooFit/xRooNode.h"

#undef  _BACKWARD_BACKWARD_WARNING_H
)DICTPAYLOAD";
    static const char* classesHeaders[] = {
"xRooBrowser", payloadCode, "@",
"xRooFit", payloadCode, "@",
"xRooFit::StoredFitResult", payloadCode, "@",
"xRooHypoSpace", payloadCode, "@",
"xRooNLLVar", payloadCode, "@",
"xRooNode", payloadCode, "@",
"xRooNode::InteractiveObject", payloadCode, "@",
nullptr
};
    static bool isInitialized = false;
    if (!isInitialized) {
      TROOT::RegisterModule("libxRooFit",
        headers, includePaths, payloadCode, fwdDeclCode,
        TriggerDictionaryInitialization_libxRooFit_Impl, {}, classesHeaders, /*hasCxxModule*/false);
      isInitialized = true;
    }
  }
  static struct DictInit {
    DictInit() {
      TriggerDictionaryInitialization_libxRooFit_Impl();
    }
  } __TheDictionaryInitializer;
}
void TriggerDictionaryInitialization_libxRooFit() {
  TriggerDictionaryInitialization_libxRooFit_Impl();
}
