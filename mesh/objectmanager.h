#pragma once


////////////////////////////////////////////////////////////////////////////////////
//	This source file is part of v71's engine
//
//	Copyright (c) 2011-2016 v71 
//
//	Permission is hereby granted, free of charge, to any person obtaining a copy
//	of this software and associated documentation files (the "Software"), to deal
//	in the Software without restriction, including without limitation the rights
//	to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
//	copies of the Software, and to permit persons to whom the Software is
//	furnished to do so, subject to the following conditions:
//
//	The above copyright notice and this permission notice shall be included in-
//	all copies or substantial portions of the Software.
//
//	THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
//	IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
//	FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
//	AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
//	LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
//	OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
//	THE SOFTWARE.

namespace vml
{
	namespace objects
	{
		
		class ObjectManager
		{

			private:

				bool Initted;
				std::string LastError;

				// -----------------------------------------------------------------
				// copy constructor is private
				// no copies allowed since classes
				// are referenced

				ObjectManager(ObjectManager &manager)
				{
					Initted = false;
				}

				// -----------------------------------------------------------------
				// overload operator is private, 
				// no copies allowed since classes
				// are referenced

				ObjectManager &operator = (ObjectManager &manager)
				{
					return *this;
				}

				// -----------------------------------------------------------------
				// free all objects

				void ReleaseAll()
				{
					Initted = false;

					LastError = "No Error";

					// log exit

					Log.Out("Object Manager", "*Releasing Object Manager*");

					// delete all objects

					for (size_t i = 0; i < Objects.size(); ++i)
					{
						delete Objects[i];
					}

					Objects.clear();
				}

			public:

				// -----------------------------------------------------------------
				// vector of objects

				std::vector< Object3d* > Objects;

				// -----------------------------------------------------------------
				// inits manager

				void Init()
				{
					// init object database
					// in this case its a simple vector of object pointers							
					
					Initted = true;
					
					LastError = "No Error";

					Log.Out("Object Manager","*Initting Object Manager*");
				
				}

				// -----------------------------------------------------------------
				// adds a new object

				void Add(Object3d *object)
				{
					if (!Initted)
						vml::os::Error("Object Manager : Cannot add object instance if Object Manager is not initted");

					// check if object pointer is null

					if (object == nullptr)
						vml::os::Error("Object Manager : Object pointer is null");

					if (!object->IsFinalized())
						vml::os::Error("Object Manager : Object is not finalized");

					// duplicates names for object aren't allowed

					for (size_t i = 0; i < Objects.size(); ++i)
					{
						if (Objects[i]->GetScreenName() == object->GetScreenName())
						{
							vml::os::Error("Object Manager : Duplicated names for objects are not allowed");
						}
					}

					// if we get here, we can store the object in the pointer vector

					Objects.emplace_back(object);
				}

				// -----------------------------------------------------------------
				// removes an object

				bool Remove(Object3d *object)
				{
					if (!Initted)
						vml::os::Error("Object Manager : Cannot get object instance if Object Manager is not initted");

					// check if object pointer is null

					if (object == nullptr)
						vml::os::Error("Object Manager : Object pointer is null");

					if (!object->IsFinalized())
						vml::os::Error("Object Manager : Object is not finalized");

					for (size_t i = 0; i < Objects.size(); ++i)
					{
						if (Objects[i] == object)
						{
						//	vml::os::Message::Warning("%s", Objects[i]->GetScreenName().c_str());
							
							delete Objects[i];

							Objects.erase(Objects.begin() + i);
							
							return true;
						}
					}

					return false;
				}

				// -----------------------------------------------------------------
				// retrieves objects given its name

				Object3d *Get(const std::string &screenname)
				{
					if (!Initted)
						vml::os::Error("Object Manager : Cannot get object instance if Object Manager is not initted");

					if (screenname.empty())
						vml::os::Error("Object Manager : Screen name cannot be null");

					std::string ScreenName = vml::strings::StringUtils::TrimAndLower(screenname);

					// use a linear search for finidng the object's name

					for (size_t i = 0; i < Objects.size(); ++i)
					{
						if (Objects[i]->GetScreenName() == ScreenName)
						{
							return Objects[i];
						}
					}

					// if we get here , name cannt be found

					vml::os::Error("Object Manager : Cannot find ' %s ' object", ScreenName.c_str());

					return nullptr;
				}

				// -----------------------------------------------------------------
				// retrieves objects given its name

				Object3d *Get( const size_t pos) const
				{
					if (!Initted)
						vml::os::Error("Object Manager : Cannot process pipeline if Object Manager is not initted");
					
					return Objects[pos];
				}

				size_t GetObjectsCount() const
				{
					if (!Initted)
						vml::os::Error("Object Manager : Cannot process pipeline if Object Manager is not initted");

					return Objects.size();
				}

				// -----------------------------------------------------------------
				// checks if object is present in database

				bool IsPresent(const std::string &screenname)
				{
					if (!Initted)
						vml::os::Error("Object Manager : Cannot search for object instance if Object Manager is not initted");

					if (screenname.empty())
						vml::os::Error("Object Manager : Screen name cannot be null");

					std::string ScreenName = vml::strings::StringUtils::TrimAndLower(screenname);

					// use a linear search for finidng the object's name

					for (size_t i = 0; i < Objects.size(); ++i)
					{
						if (Objects[i]->GetScreenName() == ScreenName)
						{
							return true;
						}
					}

					// if we get here , name cannt be found

					return false;
				}

				// -----------------------------------------------------------------
				// tranform objects 

				void TransformPipeline(vml::views::View *view)
				{
					if (!Initted)
						vml::os::Error("Object Manager : Cannot process pipeline if Object Manager is not initted");

					// transform all objects

					for (size_t i = 0; i < Objects.size(); ++i)
					{
						Objects[i]->Transform();
					}

					// cull objects outside frustum

					CullObjects(view);

				}

				// -----------------------------------------------------------------
				// tranform objects 

				void CullObjects(vml::views::View *view)
				{
					if (!Initted)
						vml::os::Error("Object Manager : Cannot process pipeline if Object Manager is not initted");

					size_t i, j;

					Object3d *Object;

					// perform frstum culling test for each object

					for (i = 0; i < Objects.size(); ++i)
					{

						// get pointer to current object

						Object = Objects[i];

						// transform each object

						Object->TransformToView(view);

						// test each object

						Object->SetCullingFlags(vml::views::frustum3d::TestAABBox(view->GetFrustumPlanes(), Object));

						// clear culling flag for each model
						// culling flags are :
						// 0 outside 
						// 1 inside
						// 2 intersected
						// Initially we set object's model to the 0 state ( outside )
						// then we perform each frustum test accordingly to 
						// object culling state

						for (j = 0; j < Object->Models.size(); ++j)
						{
							Object->Models[j]->SetCullingFlags(0);
						}

						// if object is totally inside the frustum ,
						// then each model is fully inside

						if (Object->GetCullingFlags() == Object3d::FRUSTUM_IN)
						{
							for (j = 0; j < Object->Models.size(); ++j)
							{
								Object->Models[j]->SetCullingFlags(1);
							}
						}

						// if object is interseced against frustum, 
						// test each model against the very same frustum 

						if (Object->GetCullingFlags() == Object3d::FRUSTUM_INTERSECTED)
						{
							// if the object is made of only one model the object's 
							// bounding box and the model's bounding box matches exactly
							// we perform the frustum test only once

							if (Object->Models.size() == 1)
							{
								//		vml::os::Message::Trace( L"object %s is mode of %d model\n", 
								//							  vml::strings::convert::ToWString(Object->GetScreenName()).c_str(),
								//							  Object->Models.size());

								Object->Models[0]->SetCullingFlags(2);
							}
							else
							{
								// perfrom culling test for model's axis alinged bounding box
								// and set flag accordingly to results

								for (j = 0; j < Object->Models.size(); ++j)
								{
									Object->Models[j]->SetCullingFlags(vml::views::frustum3d::TestAABBox(view->GetFrustumPlanes(), Object->Models[j]));
								}

							}
						}
					}
				}

				//---------------------------------------------------------------------
				// 

				void SetAllObjectsSelectedStateToTrue(const unsigned int childrentoo)
				{
					if (!Initted)
						vml::os::Error("Object Manager : Cannot set flags for Objects if Object Manager is not initted");

					for (size_t j = 0; j < Objects.size(); ++j)
						Objects[j]->SetSelectedToTrue(childrentoo);
				}

				//---------------------------------------------------------------------
				// 

				void SetAllObjectsSelectedStateToFalse(const unsigned int childrentoo)
				{
					if (!Initted)
						vml::os::Error("Object Manager : Cannot set flags for Objects if Object Manager is not initted");

					for (size_t j = 0; j < Objects.size(); ++j)
						Objects[j]->SetSelectedToFalse(childrentoo);
				}

				// -----------------------------------------------------------------
				// 
				
				void SetObjectSelectedStateToTrue(const size_t pos, const unsigned int childrentoo)
				{
					if (!Initted)
						vml::os::Error("Object Manager : Cannot set flags for Objects if Object Manager is not initted");

					if (Objects.size() == 0)
						return;

					Objects[pos]->SetSelectedToTrue(childrentoo);

				}

				// -----------------------------------------------------------------
				// 

				void SetObjectSelectedStateToFalse(const size_t pos, const unsigned int childrentoo)
				{
					if (!Initted)
						vml::os::Error("Object Manager : Cannot set flags for Objects if Object Manager is not initted");

					if (Objects.size() == 0)
						return;

					Objects[pos]->SetSelectedToFalse(childrentoo);

				}

				//---------------------------------------------------------------------
				// 

				void SetAllObjectsHoveredStateToTrue(const unsigned int childrentoo)
				{
					if (!Initted)
						vml::os::Error("Object Manager : Cannot set flags for Objects if Object Manager is not initted");

					for (size_t j = 0; j < Objects.size(); ++j)
						Objects[j]->SetHoveredToTrue(childrentoo);
				}

				//---------------------------------------------------------------------
				// 

				void SetAllObjectsHoveredStateToFalse(const unsigned int childrentoo)
				{
					if (!Initted)
						vml::os::Error("Object Manager : Cannot set flags for Objects if Object Manager is not initted");

					for (size_t j = 0; j < Objects.size(); ++j)
						Objects[j]->SetHoveredToFalse(childrentoo);
				}

				// ----------------------------------------------------
				//

				vml::objects::Object3d *IsMouseInsideObjects(int MouseX, int MouseY, int LeftButtonState, int RightButtonState, vml::views::View* view)
				{
					glm::vec3 start, end;

					for (size_t i = 0; i < Objects.size(); i++)
					{

						view->UnprojectPosition(MouseX, MouseY, start, end);

						const glm::vec3 *abb = Objects[i]->GetAlignedBoundingBox();

						glm::vec3 p, q;
						float tmin, tmax;

						if (vml::geo3d::intersections::AABBoxVsRay(abb[0],abb[7],start,end,p,q,tmin,tmax))
						{
							return Objects[i];
						}
						
					}

					return nullptr;
				}

				//---------------------------------------------------------------------
				// get inittied flag

				bool IsInitted()
				{
					return Initted;
				}

				const std::string &GetLastError() const 
				{ 
					return LastError; 
				}

				// -----------------------------------------------------------------
				// ctor / dtor

				ObjectManager()
				{
					Initted = false;
					LastError = "No Error";
				}

				~ObjectManager()
				{
					ReleaseAll();
				}

		};
		
	}
}