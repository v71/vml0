#pragma once

////////////////////////////////////////////////////////////////////////////////////
//	This source file is part of v71's engine
//
//	Copyright (c) 2011-2030 v71 
//
//	Permission is hereby granted, free of charge, to any person obtaining a copy
//	of this software and associated documentation files (the "Software"), to deal
//	in the Software without restriction, including without limitation the rights
//	to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
//	copies of the Software, and to permit persons to whom the Software is
//	furnished to do so, subject to the following conditions:
//
//	The above copyright notice and this permission notice shall be included in
//	all copies or substantial portions of the Software.
//
//	THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
//	IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
//	FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
//	AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
//	LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
//	OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
//	THE SOFTWARE.

////////////////////////////////////////////////////////////
// resource manager 
// the resource manager needs the log class to be initialized

namespace vml
{

	/////////////////////////////////////////////////////////////////////////////////////////////
	//

	template < class T>
	class AssetStore;

	/////////////////////////////////////////////////////////////////////////////////////////////
	//

	class Asset
	{
		private:

			// ----------------------------------------------------------------
			// private data

			template < class T>
			friend class AssetStore;

			// ----------------------------------------------------------------
			// copy constructor is private
			// no copies allowed since classes
			// are referenced

			Asset(const Asset &asset)
			{
				Instances = 0;
			}

			// ----------------------------------------------------------------
			// overload operator = is private
			// no copies allowed since classes
			// are referenced

			Asset &operator = (const Asset &asset)
			{
				return *this;
			}

		protected:

			// ----------------------------------------------------------------
			// protected data

			std::string ResourceFileName;
			int			Instances;
			std::string AssetType;

		public:

			// ----------------------------------------------------------------
			// public data

			// --------------------------------------------------------------------------------
			// getters
			
			const std::string &GetResourceFileName() const
			{
				return ResourceFileName;
			}
			
			constexpr int GetInstancesCount() const
			{
				return Instances;
			}

			const std::string &GetAssetType() const 
			{
				return AssetType; 
			}				

			// --------------------------------------------------------------------------------
			// ctor / dtor

			Asset(const std::string &key, const std::string &type,void *args)
			{
				if (key.empty())
					vml::os::Error("Asset instance : Null resource name is not allowed");

				ResourceFileName = vml::strings::StringUtils::TrimAndLower(key);
				Instances = 0;
				AssetType = type;
			}

			virtual ~Asset()
			{
			}

	};
}

/////////////////////////////////////////////////////////////////////////////////////////
// asset resource manager

namespace vml
{

	template<class T>
	class AssetStore
	{
		private:

			// --------------------------------------------------------------------------------
			// private data

			std::string Name;
			unsigned int Flags;
			std::unordered_map< std::string, T* > Cache;

			//---------------------------------------------------------------------
			// copy constructor is private
			// no copies allowed since classes
			// are referenced

			AssetStore<T>(const AssetStore<T> &manager)
			{
			}

			//---------------------------------------------------------------------
			// overload operator is private, 
			// no copies allowed since classes
			// are referenced

			AssetStore<T> &operator = (const AssetStore<T> &manager)
			{
				return *this;
			}

			// --------------------------------------------------------------------------------
			// delete all cache content

			void ReleaseAll()
			{
				if (vml::bits32::Get(Flags, VERBOSE))
				{
					vml::Log.Out(Name, "*Releasing " + Name + "*");
				}

				for (auto it = Cache.begin(); it != Cache.end(); ++it)
					delete it->second;
			}

		public:

			// --------------------------------------------------------------------------------
			// reserved bit flags

			static const unsigned int VERBOSE = vml::bits32::BIT0;
			static const unsigned int QUIET   = vml::bits32::BIT1;

			// --------------------------------------------------------------------------------
			// adds new element to the cache

			T * Load(const std::string &filename, void *args)
			{
				if (filename.empty())
					vml::os::Error("Asset Store : Null filename 1 ");

				std::string key = vml::strings::StringUtils::TrimAndLower(filename);

				auto it = Cache.find(key);

				if (it == Cache.end())
				{
					T *item = new T(filename, args);
			
					Cache.insert(std::pair<std::string, T*>(key, item));
					
					item->Instances++;

					if (vml::bits32::Get(Flags, VERBOSE))
					{
						vml::Log.Out(Name, "Adding " + key + ", instances : " + vml::strings::StringConverter::FromIntToString(item->Instances));
					}

					return item;
				}

				it->second->Instances++;

				if (vml::bits32::Get(Flags, VERBOSE))
				{
					vml::Log.Out(Name, key + " : is already loaded, instances : " + vml::strings::StringConverter::FromIntToString(it->second->Instances));
				}

				return it->second;
			}

			// --------------------------------------------------------------------------------
			// remove element from database

			bool UnLoad(const std::string &filename)
			{
				if (filename.empty())
					vml::os::Error("Asset Store : Null filename when unloading");

				std::string key = vml::strings::StringUtils::TrimAndLower(filename);
				
				auto it = Cache.find(key);

				if (it != Cache.end())
				{
						
					T *item = it->second;

					if (vml::bits32::Get(Flags, VERBOSE))
					{
						vml::Log.Out(Name, "Attemp to unload " + key + " instances : " + vml::strings::StringConverter::FromIntToString(item->Instances));
					}

					item->Instances--;

					if (item->Instances == 0)
					{
						if (vml::bits32::Get(Flags, VERBOSE))
						{
							vml::Log.Out(Name, "no more references for : " + key + ", instances : " + vml::strings::StringConverter::FromIntToString(item->Instances));
						}

						delete (it->second);
						
						Cache.erase(it);

						return true;
					}
					
				}
				else
				{
					if (vml::bits32::Get(Flags, VERBOSE))
					{
						vml::Log.Out(Name, "couldn't find : " + key);
					}
				}

				return false;
			}
			
			// --------------------------------------------------------------------------------
			// dumps content of cache map

			std::string Dump()
			{
				std::string text = Name + " : Dumping cache\n";

				for (auto it = Cache.begin(); it != Cache.end(); ++it)
				{
					T *item = it->second;

					text += item->FileName + " : instances : " + vml::strings::convert::IntToString(item->Instances) + "\n";
				}

				return text;
			}

			// --------------------------------------------------------------------------------
			// gets database name
			
			const std::string &GetName() const
			{
				return Name;
			}
			
			constexpr bool IsVerbose() const
			{
				return vml::bits32::Get(Flags, VERBOSE) == true;
			}

			constexpr bool IsQuiet() const
			{
				return vml::bits32::Get(Flags, QUIET) == true;
			}

			// --------------------------------------------------------------------------------
			// ctor / dtor

			AssetStore(const std::string &name , unsigned int flags = VERBOSE)
			{
				// check if we have a valid name 

				if (name.empty())
					vml::os::Error("Name cannot be empty");

				// sets asset store name

				Name = name;
				Flags = flags;

				bool verbose = vml::bits32::Get(Flags, VERBOSE);
				bool quiet   = vml::bits32::Get(Flags, QUIET);

				// if verbose or quiet flags are not set
				// verbose state is set as default

				if ((verbose && quiet) || (!verbose && !quiet))
					vml::bits32::SetToTrue(Flags, VERBOSE);

				if (vml::bits32::Get(Flags, VERBOSE))
				{
					vml::Log.Out(Name, "*Initting " + Name + "*");
				}
			}

			virtual ~AssetStore()
			{
				ReleaseAll();
			}

	};

}
