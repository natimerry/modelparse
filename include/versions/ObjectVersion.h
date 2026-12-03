// SPDX-License-Identifier: Apache-2.0
// C++ port of CUE4Parse/UE4/Versions/ObjectVersion.cs from CUE4Parse (099b91b).

#pragma once

#include <compare>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <initializer_list>
#include <string>

#include <dwhbll/sanify/sugar/enum.h>

namespace modelparse::versions {

namespace detail {

template <typename Version, typename Integer>
struct VersionConstant {
    Integer number;

    [[nodiscard]] constexpr Integer discriminant() const noexcept { return number; }
    [[nodiscard]] Version operator()() const { return Version(number); }
};

} // namespace detail

ENUM EUnrealEngineObjectUE5Version {
    BEGIN_VARIANT(EUnrealEngineObjectUE5Version, std::uint32_t);
    DEFINE_VARIANT(raw) = 0;
    VARIANTS(EUnrealEngineObjectUE5Version, VARIANT(raw));

    using ct = detail::VersionConstant<self_t, self_storage_t>;

    explicit EUnrealEngineObjectUE5Version(self_storage_t number) : EUnrealEngineObjectUE5Version(variant_raw{number}) {}

    [[nodiscard]] self_storage_t value() const noexcept {
        return std::get<VARIANT(raw)>(__impl_storage_t()).discriminator();
    }

    // Note that currently the oldest loadable package version is EUnrealEngineObjectUE4Version.OLDEST_LOADABLE_PACKAGE
    // this can be enabled should we ever deprecate UE4 versions entirely
    //OLDEST_LOADABLE_PACKAGE = ???,
    // The original UE5 version, at the time this was added the UE4 version was 522, so UE5 will start from 1000 to show a clear difference

    static constexpr ct INITIAL_VERSION{1000};

    // Support stripping names that are not referenced from export data
    static constexpr ct NAMES_REFERENCED_FROM_EXPORT_DATA{INITIAL_VERSION.discriminant() + 1};

    // Added a payload table of contents to the package summary
    static constexpr ct PAYLOAD_TOC{NAMES_REFERENCED_FROM_EXPORT_DATA.discriminant() + 1};

    // Added data to identify references from and to optional package
    static constexpr ct OPTIONAL_RESOURCES{PAYLOAD_TOC.discriminant() + 1};

    // Large world coordinates converts a number of core types to double components by default.
    static constexpr ct LARGE_WORLD_COORDINATES{OPTIONAL_RESOURCES.discriminant() + 1};

    // Remove package GUID from FObjectExport
    static constexpr ct REMOVE_OBJECT_EXPORT_PACKAGE_GUID{LARGE_WORLD_COORDINATES.discriminant() + 1};

    // Add IsInherited to the FObjectExport entry
    static constexpr ct TRACK_OBJECT_EXPORT_IS_INHERITED{REMOVE_OBJECT_EXPORT_PACKAGE_GUID.discriminant() + 1};

    // Replace FName asset path in FSoftObjectPath with (package name, asset name) pair FTopLevelAssetPath
    static constexpr ct FSOFTOBJECTPATH_REMOVE_ASSET_PATH_FNAMES{TRACK_OBJECT_EXPORT_IS_INHERITED.discriminant() + 1};

    // Add a soft object path list to the package summary for fast remap
    static constexpr ct ADD_SOFTOBJECTPATH_LIST{FSOFTOBJECTPATH_REMOVE_ASSET_PATH_FNAMES.discriminant() + 1};

    // Added bulk/data resource table
    static constexpr ct DATA_RESOURCES{ADD_SOFTOBJECTPATH_LIST.discriminant() + 1};

    // Added script property serialization offset to export table entries for saved, versioned packages
    static constexpr ct SCRIPT_SERIALIZATION_OFFSET{DATA_RESOURCES.discriminant() + 1};

    // Adding property tag extension,
    // Support for overridable serialization on UObject,
    // Support for overridable logic in containers
    static constexpr ct PROPERTY_TAG_EXTENSION_AND_OVERRIDABLE_SERIALIZATION{SCRIPT_SERIALIZATION_OFFSET.discriminant() + 1};

    // Added property tag complete type name and serialization type
    static constexpr ct PROPERTY_TAG_COMPLETE_TYPE_NAME{PROPERTY_TAG_EXTENSION_AND_OVERRIDABLE_SERIALIZATION.discriminant() + 1};

    // Changed UE::AssetRegistry::WritePackageData to include PackageBuildDependencies
    static constexpr ct ASSETREGISTRY_PACKAGEBUILDDEPENDENCIES{PROPERTY_TAG_COMPLETE_TYPE_NAME.discriminant() + 1};

    // Added meta data serialization offset to for saved, versioned packages
    static constexpr ct METADATA_SERIALIZATION_OFFSET{ASSETREGISTRY_PACKAGEBUILDDEPENDENCIES.discriminant() + 1};

    // Added VCells to the object graph
    static constexpr ct VERSE_CELLS{METADATA_SERIALIZATION_OFFSET.discriminant() + 1};

    // Changed PackageFileSummary to write FIoHash PackageSavedHash instead of FGuid Guid
    static constexpr ct PACKAGE_SAVED_HASH{VERSE_CELLS.discriminant() + 1};

    // OS shadow serialization of subobjects
    static constexpr ct OS_SUB_OBJECT_SHADOW_SERIALIZATION{PACKAGE_SAVED_HASH.discriminant() + 1};

    // Adds a table of hierarchical type information for imports in a package
    static constexpr ct IMPORT_TYPE_HIERARCHIES{OS_SUB_OBJECT_SHADOW_SERIALIZATION.discriminant() + 1};

    // -----<new versions can be added before this line>-------------------------------------------------
    // this needs to be the last line (see note below)
    static constexpr ct AUTOMATIC_VERSION_PLUS_ONE{IMPORT_TYPE_HIERARCHIES.discriminant() + 1};
    static constexpr ct AUTOMATIC_VERSION{AUTOMATIC_VERSION_PLUS_ONE.discriminant() - 1};
};

ENUM EUnrealEngineObjectUE4Version {
    BEGIN_VARIANT(EUnrealEngineObjectUE4Version, std::int32_t);
    DEFINE_VARIANT(raw) = 0;
    VARIANTS(EUnrealEngineObjectUE4Version, VARIANT(raw));

    using ct = detail::VersionConstant<self_t, self_storage_t>;

    explicit EUnrealEngineObjectUE4Version(self_storage_t number) : EUnrealEngineObjectUE4Version(variant_raw{number}) {}

    [[nodiscard]] self_storage_t value() const noexcept {
        return std::get<VARIANT(raw)>(__impl_storage_t()).discriminator();
    }

    static constexpr ct DETERMINE_BY_GAME{0};

    // Pre-release UE4 file versions

    // Added array support to blueprints
    static constexpr ct ADD_PINTYPE_ARRAY{108};
    // Remove redundant key from raw animation data
    static constexpr ct REMOVE_REDUNDANT_KEY{ADD_PINTYPE_ARRAY.discriminant() + 1};
    // Changing from WORDs to UINTs in the shader cache serialization, needs a new version
    static constexpr ct SUPPORT_LARGE_SHADERS{REMOVE_REDUNDANT_KEY.discriminant() + 1};
    // Added material functions to FMaterialShaderMapId
    static constexpr ct FUNCTIONS_IN_SHADERMAPID{SUPPORT_LARGE_SHADERS.discriminant() + 1};
    // Added asset registry tags to the package summary so the editor can learn more about the assets in the package without loading it
    static constexpr ct ASSET_REGISTRY_TAGS{FUNCTIONS_IN_SHADERMAPID.discriminant() + 1};
    // Removed DontSortCategories option to classes
    static constexpr ct DONTSORTCATEGORIES_REMOVED{ASSET_REGISTRY_TAGS.discriminant() + 1};
    // Added Tiled navmesh generation and redone navmesh serialization
    static constexpr ct TILED_NAVMESH{DONTSORTCATEGORIES_REMOVED.discriminant() + 1};
    // Removed old pylon-based navigation mesh system
    static constexpr ct REMOVED_OLD_NAVMESH{TILED_NAVMESH.discriminant() + 1};
    // AnimNotify name change
    static constexpr ct ANIMNOTIFY_NAMECHANGE{REMOVED_OLD_NAVMESH.discriminant() + 1};
    // Removed/consolidated some properties used only in the header parser that should never be serialized
    static constexpr ct CONSOLIDATE_HEADER_PARSER_ONLY_PROPERTIES{ANIMNOTIFY_NAMECHANGE.discriminant() + 1};
    // Made ComponentNameToDefaultObjectMap non-serialized
    static constexpr ct STOPPED_SERIALIZING_COMPONENTNAMETODEFAULTOBJECTMAP{CONSOLIDATE_HEADER_PARSER_ONLY_PROPERTIES.discriminant() + 1};
    // Reset ModifyFrequency on static lights
    static constexpr ct RESET_MODIFYFREQUENCY_STATICLIGHTS{STOPPED_SERIALIZING_COMPONENTNAMETODEFAULTOBJECTMAP.discriminant() + 1};
    // Add a GUID to SoundNodeWave
    static constexpr ct ADD_SOUNDNODEWAVE_GUID{RESET_MODIFYFREQUENCY_STATICLIGHTS.discriminant() + 1};
    // Add audio to DDC
    static constexpr ct ADD_SOUNDNODEWAVE_TO_DDC{ADD_SOUNDNODEWAVE_GUID.discriminant() + 1};
    // - Fix for Material Blend Mode override
    static constexpr ct MATERIAL_BLEND_OVERRIDE{ADD_SOUNDNODEWAVE_TO_DDC.discriminant() + 1};
    // Ability to save cooked audio
    static constexpr ct ADD_COOKED_TO_SOUND_NODE_WAVE{MATERIAL_BLEND_OVERRIDE.discriminant() + 1};
    // Update the derived data key for textures.
    static constexpr ct TEXTURE_DERIVED_DATA2{ADD_COOKED_TO_SOUND_NODE_WAVE.discriminant() + 1};
    // Textures can now be cooked into packages
    static constexpr ct ADD_COOKED_TO_TEXTURE2D{TEXTURE_DERIVED_DATA2.discriminant() + 1};
    // Ability to save cooked PhysX meshes
    static constexpr ct ADD_COOKED_TO_BODY_SETUP{ADD_COOKED_TO_TEXTURE2D.discriminant() + 1};
    // Blueprint saved before this may need Event Graph change to Local/Server Graph
    static constexpr ct ADD_KISMETNETWORKGRAPHS{ADD_COOKED_TO_BODY_SETUP.discriminant() + 1};
    // - Added material quality level switches
    static constexpr ct MATERIAL_QUALITY_LEVEL_SWITCH{ADD_KISMETNETWORKGRAPHS.discriminant() + 1};
    // - Debugging material shader uniform expression sets.
    static constexpr ct DEBUG_MATERIALSHADER_UNIFORM_EXPRESSIONS{MATERIAL_QUALITY_LEVEL_SWITCH.discriminant() + 1};
    // Removed StripData
    static constexpr ct REMOVED_STRIP_DATA{DEBUG_MATERIALSHADER_UNIFORM_EXPRESSIONS.discriminant() + 1};
    // Setting RF_Transactional object flag on blueprint's SimpleConstructionScript
    static constexpr ct FLAG_SCS_TRANSACTIONAL{REMOVED_STRIP_DATA.discriminant() + 1};
    // - Fixing chunk bounding boxes in imported NxDestructibleAssets.
    static constexpr ct NX_DESTRUCTIBLE_ASSET_CHUNK_BOUNDS_FIX{FLAG_SCS_TRANSACTIONAL.discriminant() + 1};
    // Add support for StaticMesh sockets
    static constexpr ct STATIC_MESH_SOCKETS{NX_DESTRUCTIBLE_ASSET_CHUNK_BOUNDS_FIX.discriminant() + 1};
    // - Removed extra skelmesh vert weights
    static constexpr ct REMOVE_EXTRA_SKELMESH_VERTEX_INFLUENCES{STATIC_MESH_SOCKETS.discriminant() + 1};
    // - Change UCurve objects to use FRichCurve
    static constexpr ct UCURVE_USING_RICHCURVES{REMOVE_EXTRA_SKELMESH_VERTEX_INFLUENCES.discriminant() + 1};
    // Add support for inline shaders
    static constexpr ct INLINE_SHADERS{UCURVE_USING_RICHCURVES.discriminant() + 1};
    // Change additive types to include mesh rotation only to be baked
    static constexpr ct ADDITIVE_TYPE_CHANGE{INLINE_SHADERS.discriminant() + 1};
    // Readd cooker versioning to package
    static constexpr ct READD_COOKER{ADDITIVE_TYPE_CHANGE.discriminant() + 1};
    // Serialize class properties
    static constexpr ct ADDED_SCRIPT_SERIALIZATION_FOR_BLUEPRINT_GENERATED_CLASSES{READD_COOKER.discriminant() + 1};
    // Variable UBoolProperty size.
    static constexpr ct VARIABLE_BITFIELD_SIZE{ADDED_SCRIPT_SERIALIZATION_FOR_BLUEPRINT_GENERATED_CLASSES.discriminant() + 1};
    // Fix skeletons which only list active bones in their required bones list.
    static constexpr ct FIX_REQUIRED_BONES{VARIABLE_BITFIELD_SIZE.discriminant() + 1};
    // Switched 'cooked package' version to simply be the package version itself.
    static constexpr ct COOKED_PACKAGE_VERSION_IS_PACKAGE_VERSION{FIX_REQUIRED_BONES.discriminant() + 1};
    // Refactor how texture source art is stored to better isolate editor-only data.
    static constexpr ct TEXTURE_SOURCE_ART_REFACTOR{COOKED_PACKAGE_VERSION_IS_PACKAGE_VERSION.discriminant() + 1};
    // Add additional settings to static and skeletal mesh optimization struct (FStaticMeshOptimizationSettings and FSkeletalMeshOptimizationSettings)
    static constexpr ct ADDED_EXTRA_MESH_OPTIMIZATION_SETTINGS{TEXTURE_SOURCE_ART_REFACTOR.discriminant() + 1};
    // Add BodySetup to DestructibleMesh, use it to store the destructible physical material.
    static constexpr ct DESTRUCTIBLE_MESH_BODYSETUP_HOLDS_PHYSICAL_MATERIAL{ADDED_EXTRA_MESH_OPTIMIZATION_SETTINGS.discriminant() + 1};
    // Remove USequence class and references
    static constexpr ct REMOVE_USEQUENCE{DESTRUCTIBLE_MESH_BODYSETUP_HOLDS_PHYSICAL_MATERIAL.discriminant() + 1};
    // Added by-ref parameters to blueprints
    static constexpr ct ADD_PINTYPE_BYREF{REMOVE_USEQUENCE.discriminant() + 1};
    // Change to make public blueprint variables 'read only'
    static constexpr ct PUBLIC_BLUEPRINT_VARS_READONLY{ADD_PINTYPE_BYREF.discriminant() + 1};
    // change HiddenGame, DrawInGame, DrawInEditor to bVisible, and bHiddenInGame
    static constexpr ct VISIBILITY_FLAG_CHANGES{PUBLIC_BLUEPRINT_VARS_READONLY.discriminant() + 1};
    // change Light/Fog/Blur bEnable to use bVisible
    static constexpr ct REMOVE_COMPONENT_ENABLED_FLAG{VISIBILITY_FLAG_CHANGES.discriminant() + 1};
    // change Particle/Audio/Thrust/RadialForce bEnable/bAutoPlay to use bAutoActivate
    static constexpr ct CONFORM_COMPONENT_ACTIVATE_FLAG{REMOVE_COMPONENT_ENABLED_FLAG.discriminant() + 1};
    // make the 'mesh to import vertex map' in skelmesh always loaded so it can be used by vertex anim
    static constexpr ct ADD_SKELMESH_MESHTOIMPORTVERTEXMAP{CONFORM_COMPONENT_ACTIVATE_FLAG.discriminant() + 1};
    // remove serialization for properties added with UE3 version 864 serialization
    static constexpr ct REMOVE_UE3_864_SERIALIZATION{ADD_SKELMESH_MESHTOIMPORTVERTEXMAP.discriminant() + 1};
    // Spherical harmonic lightmaps
    static constexpr ct SH_LIGHTMAPS{REMOVE_UE3_864_SERIALIZATION.discriminant() + 1};
    // Removed per-shader DDC entries
    static constexpr ct REMOVED_PERSHADER_DDC{SH_LIGHTMAPS.discriminant() + 1};
    // Core split into Core and CoreUObject
    static constexpr ct CORE_SPLIT{REMOVED_PERSHADER_DDC.discriminant() + 1};
    // Removed some compile outputs being stored in FMaterial
    static constexpr ct REMOVED_FMATERIAL_COMPILE_OUTPUTS{CORE_SPLIT.discriminant() + 1};
    // New physical material model
    static constexpr ct PHYSICAL_MATERIAL_MODEL{REMOVED_FMATERIAL_COMPILE_OUTPUTS.discriminant() + 1};
    // Added a usage to FMaterialShaderMapId
    static constexpr ct ADDED_MATERIALSHADERMAP_USAGE{PHYSICAL_MATERIAL_MODEL.discriminant() + 1};
    // Covert blueprint PropertyFlags from int32 to uint64
    static constexpr ct BLUEPRINT_PROPERTYFLAGS_SIZE_CHANGE{ADDED_MATERIALSHADERMAP_USAGE.discriminant() + 1};
    // Consolidate UpdateSkelWhenNotRendered and TickAnimationWhenNotRendered to enum
    static constexpr ct CONSOLIDATE_SKINNEDMESH_UPDATE_FLAGS{BLUEPRINT_PROPERTYFLAGS_SIZE_CHANGE.discriminant() + 1};
    // Remove Internal Archetype
    static constexpr ct REMOVE_INTERNAL_ARCHETYPE{CONSOLIDATE_SKINNEDMESH_UPDATE_FLAGS.discriminant() + 1};
    // Remove Internal Archetype
    static constexpr ct REMOVE_ARCHETYPE_INDEX_FROM_LINKER_TABLES{REMOVE_INTERNAL_ARCHETYPE.discriminant() + 1};
    // Made change to UK2Node_Variable so that VariableSourceClass is NULL if bSelfContext is TRUE
    static constexpr ct VARK2NODE_NULL_VARSRCCLASS_ON_SELF{REMOVE_ARCHETYPE_INDEX_FROM_LINKER_TABLES.discriminant() + 1};
    // Removed SpecularBoost
    static constexpr ct REMOVED_SPECULAR_BOOST{VARK2NODE_NULL_VARSRCCLASS_ON_SELF.discriminant() + 1};
    // Add CPF_BlueprintVisible flag
    static constexpr ct ADD_KISMETVISIBLE{REMOVED_SPECULAR_BOOST.discriminant() + 1};
    // UDistribution* objects moved to PostInitProperties.
    static constexpr ct MOVE_DISTRIBUITONS_TO_POSTINITPROPS{ADD_KISMETVISIBLE.discriminant() + 1};
    // Add optimized shadow-only index buffers to static meshes.
    static constexpr ct SHADOW_ONLY_INDEX_BUFFERS{MOVE_DISTRIBUITONS_TO_POSTINITPROPS.discriminant() + 1};
    // Changed indirect lighting volume sample format
    static constexpr ct CHANGED_VOLUME_SAMPLE_FORMAT{SHADOW_ONLY_INDEX_BUFFERS.discriminant() + 1};
    /** Change bool bEnableCollision in BodyInstance to enum CollisionEnabled */
    static constexpr ct CHANGE_BENABLECOLLISION_TO_COLLISIONENABLED{CHANGED_VOLUME_SAMPLE_FORMAT.discriminant() + 1};
    // Changed irrelevant light guids
    static constexpr ct CHANGED_IRRELEVANT_LIGHT_GUIDS{CHANGE_BENABLECOLLISION_TO_COLLISIONENABLED.discriminant() + 1};
    /** Rename bDisableAllRigidBody to bCreatePhysicsState */
    static constexpr ct RENAME_DISABLEALLRIGIDBODIES{CHANGED_IRRELEVANT_LIGHT_GUIDS.discriminant() + 1};
    // Unified SoundNodeAttenuation settings with other attenuation settings
    static constexpr ct SOUND_NODE_ATTENUATION_SETTINGS_CHANGE{RENAME_DISABLEALLRIGIDBODIES.discriminant() + 1};
    // Add a NodeGuid to EdGraphNode, upping version to generate for existing nodes
    static constexpr ct ADD_EDGRAPHNODE_GUID{SOUND_NODE_ATTENUATION_SETTINGS_CHANGE.discriminant() + 1};
    // Fix the outer of InterpData objects
    static constexpr ct FIX_INTERPDATA_OUTERS{ADD_EDGRAPHNODE_GUID.discriminant() + 1};
    // Natively serialize blueprint core classes
    static constexpr ct BLUEPRINT_NATIVE_SERIALIZATION{FIX_INTERPDATA_OUTERS.discriminant() + 1};
    // Inherit SoundNode from EdGraphNOde
    static constexpr ct SOUND_NODE_INHERIT_FROM_ED_GRAPH_NODE{BLUEPRINT_NATIVE_SERIALIZATION.discriminant() + 1};
    // Unify ambient sound actor classes in to single ambient actor class
    static constexpr ct UNIFY_AMBIENT_SOUND_ACTORS{SOUND_NODE_INHERIT_FROM_ED_GRAPH_NODE.discriminant() + 1};
    // Lightmap compression
    static constexpr ct LIGHTMAP_COMPRESSION{UNIFY_AMBIENT_SOUND_ACTORS.discriminant() + 1};
    // MorphTarget data type integration to curve
    static constexpr ct MORPHTARGET_CURVE_INTEGRATION{LIGHTMAP_COMPRESSION.discriminant() + 1};
    // Fix LevelScriptBlueprints being standalone
    static constexpr ct CLEAR_STANDALONE_FROM_LEVEL_SCRIPT_BLUEPRINTS{MORPHTARGET_CURVE_INTEGRATION.discriminant() + 1};
    // Natively serialize blueprint core classes
    static constexpr ct NO_INTERFACE_PROPERTY{CLEAR_STANDALONE_FROM_LEVEL_SCRIPT_BLUEPRINTS.discriminant() + 1};
    // Category field moved to metadata.
    static constexpr ct CATEGORY_MOVED_TO_METADATA{NO_INTERFACE_PROPERTY.discriminant() + 1};
    // We removed the ctor link flag, this just clears this flag on load for future use
    static constexpr ct REMOVE_CTOR_LINK{CATEGORY_MOVED_TO_METADATA.discriminant() + 1};
    // Short to long package name associations removal.
    static constexpr ct REMOVE_SHORT_PACKAGE_NAME_ASSOCIATIONS{REMOVE_CTOR_LINK.discriminant() + 1};
    // Add bCreatedByConstructionScript flag to ActorComponent
    static constexpr ct ADD_CREATEDBYCONSTRUCTIONSCRIPT{REMOVE_SHORT_PACKAGE_NAME_ASSOCIATIONS.discriminant() + 1};
    // Fix loading of bogus NxDestructibleAssetAuthoring
    static constexpr ct NX_DESTRUCTIBLE_ASSET_AUTHORING_LOAD_FIX{ADD_CREATEDBYCONSTRUCTIONSCRIPT.discriminant() + 1};
    // Added angular constraint options
    static constexpr ct ANGULAR_CONSTRAINT_OPTIONS{NX_DESTRUCTIBLE_ASSET_AUTHORING_LOAD_FIX.discriminant() + 1};
    /** Changed material expression constants 3 and 4 to use a FLinearColor rather than separate floats to make it more artist friendly */
    static constexpr ct CHANGE_MATERIAL_EXPRESSION_CONSTANTS_TO_LINEARCOLOR{ANGULAR_CONSTRAINT_OPTIONS.discriminant() + 1};
    // Added built lighting flag to primitive component
    static constexpr ct PRIMITIVE_BUILT_LIGHTING_FLAG{CHANGE_MATERIAL_EXPRESSION_CONSTANTS_TO_LINEARCOLOR.discriminant() + 1};
    // Added Counter for atmospheric fog
    static constexpr ct ATMOSPHERIC_FOG_CACHE_TEXTURE{PRIMITIVE_BUILT_LIGHTING_FLAG.discriminant() + 1};
    // Ressurrected precomputed shadowmaps
    static constexpr ct PRECOMPUTED_SHADOW_MAPS{ATMOSPHERIC_FOG_CACHE_TEXTURE.discriminant() + 1};
    // Eliminated use of distribution for USoundNodeModulatorContinuous
    static constexpr ct MODULATOR_CONTINUOUS_NO_DISTRIBUTION{PRECOMPUTED_SHADOW_MAPS.discriminant() + 1};
    // Added a 4-byte magic number at the end of the package for file corruption validation
    static constexpr ct PACKAGE_MAGIC_POSTTAG{MODULATOR_CONTINUOUS_NO_DISTRIBUTION.discriminant() + 1};
    // Discard invalid irrelevant lights
    static constexpr ct TOSS_IRRELEVANT_LIGHTS{PACKAGE_MAGIC_POSTTAG.discriminant() + 1};
    // Removed NetIndex
    static constexpr ct REMOVE_NET_INDEX{TOSS_IRRELEVANT_LIGHTS.discriminant() + 1};
    // Moved blueprint authoritative data from Skeleton CDO to the Generated CDO
    static constexpr ct BLUEPRINT_CDO_MIGRATION{REMOVE_NET_INDEX.discriminant() + 1};
    // Bulkdata is stored at the end of package files and can be located at offsets > 2GB
    static constexpr ct BULKDATA_AT_LARGE_OFFSETS{BLUEPRINT_CDO_MIGRATION.discriminant() + 1};
    // Explicitly track whether streaming texture data has been built
    static constexpr ct EXPLICIT_STREAMING_TEXTURE_BUILT{BULKDATA_AT_LARGE_OFFSETS.discriminant() + 1};
    // Precomputed shadowmaps on bsp and landscape
    static constexpr ct PRECOMPUTED_SHADOW_MAPS_BSP{EXPLICIT_STREAMING_TEXTURE_BUILT.discriminant() + 1};
    // Refactor of static mesh build pipeline.
    static constexpr ct STATIC_MESH_REFACTOR{PRECOMPUTED_SHADOW_MAPS_BSP.discriminant() + 1};
    // Remove cached static mesh streaming texture factors. They have been moved to derived data.
    static constexpr ct REMOVE_CACHED_STATIC_MESH_STREAMING_FACTORS{STATIC_MESH_REFACTOR.discriminant() + 1};
    // Added Atmospheric fog Material support
    static constexpr ct ATMOSPHERIC_FOG_MATERIAL{REMOVE_CACHED_STATIC_MESH_STREAMING_FACTORS.discriminant() + 1};
    // Fixup BSP brush type
    static constexpr ct FIX_BSP_BRUSH_TYPE{ATMOSPHERIC_FOG_MATERIAL.discriminant() + 1};
    // Removed ClientDestroyedActorContent from UWorld
    static constexpr ct REMOVE_CLIENTDESTROYEDACTORCONTENT{FIX_BSP_BRUSH_TYPE.discriminant() + 1};
    // Added SoundCueGraph for new SoundCue editor
    static constexpr ct SOUND_CUE_GRAPH_EDITOR{REMOVE_CLIENTDESTROYEDACTORCONTENT.discriminant() + 1};
    // Strip TransLevelMoveBuffers out of Worlds
    static constexpr ct STRIP_TRANS_LEVEL_MOVE_BUFFER{SOUND_CUE_GRAPH_EDITOR.discriminant() + 1};
    // Deprecated PrimitiveComponent.bNoEncroachCheck
    static constexpr ct DEPRECATED_BNOENCROACHCHECK{STRIP_TRANS_LEVEL_MOVE_BUFFER.discriminant() + 1};
    // Light component bUseIESBrightness now defaults to false
    static constexpr ct LIGHTS_USE_IES_BRIGHTNESS_DEFAULT_CHANGED{DEPRECATED_BNOENCROACHCHECK.discriminant() + 1};
    // Material attributes multiplex
    static constexpr ct MATERIAL_ATTRIBUTES_MULTIPLEX{LIGHTS_USE_IES_BRIGHTNESS_DEFAULT_CHANGED.discriminant() + 1};
    // Renamed & moved TSF_RGBA8/E8 to TSF_BGRA8/E8
    static constexpr ct TEXTURE_FORMAT_RGBA_SWIZZLE{MATERIAL_ATTRIBUTES_MULTIPLEX.discriminant() + 1};
    // Package summary stores the offset to the beginning of the area where the bulkdata gets stored */
    static constexpr ct SUMMARY_HAS_BULKDATA_OFFSET{TEXTURE_FORMAT_RGBA_SWIZZLE.discriminant() + 1};
    // The SimpleConstructionScript now marks the default root component as transactional, and bCreatedByConstructionScript true
    static constexpr ct DEFAULT_ROOT_COMP_TRANSACTIONAL{SUMMARY_HAS_BULKDATA_OFFSET.discriminant() + 1};
    // Hashed material compile output stored in packages to detect mismatches
    static constexpr ct HASHED_MATERIAL_OUTPUT{DEFAULT_ROOT_COMP_TRANSACTIONAL.discriminant() + 1};


    static constexpr ct OLDEST_LOADABLE_PACKAGE{214};

    // Removed restriction on blueprint-exposed variables from being read-only
    static constexpr ct BLUEPRINT_VARS_NOT_READ_ONLY{OLDEST_LOADABLE_PACKAGE.discriminant() + 1};
    // Added manually serialized element to UStaticMesh (precalculated nav collision)
    static constexpr ct STATIC_MESH_STORE_NAV_COLLISION{BLUEPRINT_VARS_NOT_READ_ONLY.discriminant() + 1};
    // Changed property name for atmospheric fog
    static constexpr ct ATMOSPHERIC_FOG_DECAY_NAME_CHANGE{STATIC_MESH_STORE_NAV_COLLISION.discriminant() + 1};
    // Change many properties/functions from Translation to Location
    static constexpr ct SCENECOMP_TRANSLATION_TO_LOCATION{ATMOSPHERIC_FOG_DECAY_NAME_CHANGE.discriminant() + 1};
    // Material attributes reordering
    static constexpr ct MATERIAL_ATTRIBUTES_REORDERING{SCENECOMP_TRANSLATION_TO_LOCATION.discriminant() + 1};
    // Collision Profile setting has been added, and all components that exists has to be properly upgraded
    static constexpr ct COLLISION_PROFILE_SETTING{MATERIAL_ATTRIBUTES_REORDERING.discriminant() + 1};
    // Making the blueprint's skeleton class transient
    static constexpr ct BLUEPRINT_SKEL_TEMPORARY_TRANSIENT{COLLISION_PROFILE_SETTING.discriminant() + 1};
    // Making the blueprint's skeleton class serialized again
    static constexpr ct BLUEPRINT_SKEL_SERIALIZED_AGAIN{BLUEPRINT_SKEL_TEMPORARY_TRANSIENT.discriminant() + 1};
    // Blueprint now controls replication settings again
    static constexpr ct BLUEPRINT_SETS_REPLICATION{BLUEPRINT_SKEL_SERIALIZED_AGAIN.discriminant() + 1};
    // Added level info used by World browser
    static constexpr ct WORLD_LEVEL_INFO{BLUEPRINT_SETS_REPLICATION.discriminant() + 1};
    // Changed capsule height to capsule half-height (afterwards)
    static constexpr ct AFTER_CAPSULE_HALF_HEIGHT_CHANGE{WORLD_LEVEL_INFO.discriminant() + 1};
    // Added Namepace, GUID (Key) and Flags to FText
    static constexpr ct ADDED_NAMESPACE_AND_KEY_DATA_TO_FTEXT{AFTER_CAPSULE_HALF_HEIGHT_CHANGE.discriminant() + 1};
    // Attenuation shapes
    static constexpr ct ATTENUATION_SHAPES{ADDED_NAMESPACE_AND_KEY_DATA_TO_FTEXT.discriminant() + 1};
    // Use IES texture multiplier even when IES brightness is not being used
    static constexpr ct LIGHTCOMPONENT_USE_IES_TEXTURE_MULTIPLIER_ON_NON_IES_BRIGHTNESS{ATTENUATION_SHAPES.discriminant() + 1};
    // Removed InputComponent as a blueprint addable component
    static constexpr ct REMOVE_INPUT_COMPONENTS_FROM_BLUEPRINTS{LIGHTCOMPONENT_USE_IES_TEXTURE_MULTIPLIER_ON_NON_IES_BRIGHTNESS.discriminant() + 1};
    // Use an FMemberReference struct in UK2Node_Variable
    static constexpr ct VARK2NODE_USE_MEMBERREFSTRUCT{REMOVE_INPUT_COMPONENTS_FROM_BLUEPRINTS.discriminant() + 1};
    // Refactored material expression inputs for UMaterialExpressionSceneColor and UMaterialExpressionSceneDepth
    static constexpr ct REFACTOR_MATERIAL_EXPRESSION_SCENECOLOR_AND_SCENEDEPTH_INPUTS{VARK2NODE_USE_MEMBERREFSTRUCT.discriminant() + 1};
    // Spline meshes changed from Z forwards to configurable
    static constexpr ct SPLINE_MESH_ORIENTATION{REFACTOR_MATERIAL_EXPRESSION_SCENECOLOR_AND_SCENEDEPTH_INPUTS.discriminant() + 1};
    // Added ReverbEffect asset type
    static constexpr ct REVERB_EFFECT_ASSET_TYPE{SPLINE_MESH_ORIENTATION.discriminant() + 1};
    // changed max texcoords from 4 to 8
    static constexpr ct MAX_TEXCOORD_INCREASED{REVERB_EFFECT_ASSET_TYPE.discriminant() + 1};
    // static meshes changed to support SpeedTrees
    static constexpr ct SPEEDTREE_STATICMESH{MAX_TEXCOORD_INCREASED.discriminant() + 1};
    // Landscape component reference between landscape component and collision component
    static constexpr ct LANDSCAPE_COMPONENT_LAZY_REFERENCES{SPEEDTREE_STATICMESH.discriminant() + 1};
    // Refactored UK2Node_CallFunction to use FMemberReference
    static constexpr ct SWITCH_CALL_NODE_TO_USE_MEMBER_REFERENCE{LANDSCAPE_COMPONENT_LAZY_REFERENCES.discriminant() + 1};
    // Added fixup step to remove skeleton class references from blueprint objects
    static constexpr ct ADDED_SKELETON_ARCHIVER_REMOVAL{SWITCH_CALL_NODE_TO_USE_MEMBER_REFERENCE.discriminant() + 1};
    // See above, take 2.
    static constexpr ct ADDED_SKELETON_ARCHIVER_REMOVAL_SECOND_TIME{ADDED_SKELETON_ARCHIVER_REMOVAL.discriminant() + 1};
    // Making the skeleton class on blueprints transient
    static constexpr ct BLUEPRINT_SKEL_CLASS_TRANSIENT_AGAIN{ADDED_SKELETON_ARCHIVER_REMOVAL_SECOND_TIME.discriminant() + 1};
    // UClass knows if it's been cooked
    static constexpr ct ADD_COOKED_TO_UCLASS{BLUEPRINT_SKEL_CLASS_TRANSIENT_AGAIN.discriminant() + 1};
    // Deprecated static mesh thumbnail properties were removed
    static constexpr ct DEPRECATED_STATIC_MESH_THUMBNAIL_PROPERTIES_REMOVED{ADD_COOKED_TO_UCLASS.discriminant() + 1};
    // Added collections in material shader map ids
    static constexpr ct COLLECTIONS_IN_SHADERMAPID{DEPRECATED_STATIC_MESH_THUMBNAIL_PROPERTIES_REMOVED.discriminant() + 1};
    // Renamed some Movement Component properties, added PawnMovementComponent
    static constexpr ct REFACTOR_MOVEMENT_COMPONENT_HIERARCHY{COLLECTIONS_IN_SHADERMAPID.discriminant() + 1};
    // Swap UMaterialExpressionTerrainLayerSwitch::LayerUsed/LayerNotUsed the correct way round
    static constexpr ct FIX_TERRAIN_LAYER_SWITCH_ORDER{REFACTOR_MOVEMENT_COMPONENT_HIERARCHY.discriminant() + 1};
    // Remove URB_ConstraintSetup
    static constexpr ct ALL_PROPS_TO_CONSTRAINTINSTANCE{FIX_TERRAIN_LAYER_SWITCH_ORDER.discriminant() + 1};
    // Low quality directional lightmaps
    static constexpr ct LOW_QUALITY_DIRECTIONAL_LIGHTMAPS{ALL_PROPS_TO_CONSTRAINTINSTANCE.discriminant() + 1};
    // Added NoiseEmitterComponent and removed related Pawn properties.
    static constexpr ct ADDED_NOISE_EMITTER_COMPONENT{LOW_QUALITY_DIRECTIONAL_LIGHTMAPS.discriminant() + 1};
    // Add text component vertical alignment
    static constexpr ct ADD_TEXT_COMPONENT_VERTICAL_ALIGNMENT{ADDED_NOISE_EMITTER_COMPONENT.discriminant() + 1};
    // Added AssetImportData for FBX asset types, deprecating SourceFilePath and SourceFileTimestamp
    static constexpr ct ADDED_FBX_ASSET_IMPORT_DATA{ADD_TEXT_COMPONENT_VERTICAL_ALIGNMENT.discriminant() + 1};
    // Remove LevelBodySetup from ULevel
    static constexpr ct REMOVE_LEVELBODYSETUP{ADDED_FBX_ASSET_IMPORT_DATA.discriminant() + 1};
    // Refactor character crouching
    static constexpr ct REFACTOR_CHARACTER_CROUCH{REMOVE_LEVELBODYSETUP.discriminant() + 1};
    // Trimmed down material shader debug information.
    static constexpr ct SMALLER_DEBUG_MATERIALSHADER_UNIFORM_EXPRESSIONS{REFACTOR_CHARACTER_CROUCH.discriminant() + 1};
    // APEX Clothing
    static constexpr ct APEX_CLOTH{SMALLER_DEBUG_MATERIALSHADER_UNIFORM_EXPRESSIONS.discriminant() + 1};
    // Change Collision Channel to save only modified ones than all of them
    // @note!!! once we pass this CL, we can rename FCollisionResponseContainer enum values
    // we should rename to match ECollisionChannel
    static constexpr ct SAVE_COLLISIONRESPONSE_PER_CHANNEL{APEX_CLOTH.discriminant() + 1};
    // Added Landscape Spline editor meshes
    static constexpr ct ADDED_LANDSCAPE_SPLINE_EDITOR_MESH{SAVE_COLLISIONRESPONSE_PER_CHANNEL.discriminant() + 1};
    // Fixup input expressions for reading from refraction material attributes.
    static constexpr ct CHANGED_MATERIAL_REFACTION_TYPE{ADDED_LANDSCAPE_SPLINE_EDITOR_MESH.discriminant() + 1};
    // Refactor projectile movement, along with some other movement component work.
    static constexpr ct REFACTOR_PROJECTILE_MOVEMENT{CHANGED_MATERIAL_REFACTION_TYPE.discriminant() + 1};
    // Remove PhysicalMaterialProperty and replace with user defined enum
    static constexpr ct REMOVE_PHYSICALMATERIALPROPERTY{REFACTOR_PROJECTILE_MOVEMENT.discriminant() + 1};
    // Removed all compile outputs from FMaterial
    static constexpr ct PURGED_FMATERIAL_COMPILE_OUTPUTS{REMOVE_PHYSICALMATERIALPROPERTY.discriminant() + 1};
    // Ability to save cooked PhysX meshes to Landscape
    static constexpr ct ADD_COOKED_TO_LANDSCAPE{PURGED_FMATERIAL_COMPILE_OUTPUTS.discriminant() + 1};
    // Change how input component consumption works
    static constexpr ct CONSUME_INPUT_PER_BIND{ADD_COOKED_TO_LANDSCAPE.discriminant() + 1};
    // Added new Graph based SoundClass Editor
    static constexpr ct SOUND_CLASS_GRAPH_EDITOR{CONSUME_INPUT_PER_BIND.discriminant() + 1};
    // Fixed terrain layer node guids which was causing artifacts
    static constexpr ct FIXUP_TERRAIN_LAYER_NODES{SOUND_CLASS_GRAPH_EDITOR.discriminant() + 1};
    // Added clamp min/max swap check to catch older materials
    static constexpr ct RETROFIT_CLAMP_EXPRESSIONS_SWAP{FIXUP_TERRAIN_LAYER_NODES.discriminant() + 1};
    // Remove static/movable/stationary light classes
    static constexpr ct REMOVE_LIGHT_MOBILITY_CLASSES{RETROFIT_CLAMP_EXPRESSIONS_SWAP.discriminant() + 1};
    // Refactor the way physics blending works to allow partial blending
    static constexpr ct REFACTOR_PHYSICS_BLENDING{REMOVE_LIGHT_MOBILITY_CLASSES.discriminant() + 1};
    // WorldLevelInfo: Added reference to parent level and streaming distance
    static constexpr ct WORLD_LEVEL_INFO_UPDATED{REFACTOR_PHYSICS_BLENDING.discriminant() + 1};
    // Fixed cooking of skeletal/static meshes due to bad serialization logic
    static constexpr ct STATIC_SKELETAL_MESH_SERIALIZATION_FIX{WORLD_LEVEL_INFO_UPDATED.discriminant() + 1};
    // Removal of InterpActor and PhysicsActor
    static constexpr ct REMOVE_STATICMESH_MOBILITY_CLASSES{STATIC_SKELETAL_MESH_SERIALIZATION_FIX.discriminant() + 1};
    // Refactor physics transforms
    static constexpr ct REFACTOR_PHYSICS_TRANSFORMS{REMOVE_STATICMESH_MOBILITY_CLASSES.discriminant() + 1};
    // Remove zero triangle sections from static meshes and compact material indices.
    static constexpr ct REMOVE_ZERO_TRIANGLE_SECTIONS{REFACTOR_PHYSICS_TRANSFORMS.discriminant() + 1};
    // Add param for deceleration in character movement instead of using acceleration.
    static constexpr ct CHARACTER_MOVEMENT_DECELERATION{REMOVE_ZERO_TRIANGLE_SECTIONS.discriminant() + 1};
    // Made ACameraActor use a UCameraComponent for parameter storage, etc...
    static constexpr ct CAMERA_ACTOR_USING_CAMERA_COMPONENT{CHARACTER_MOVEMENT_DECELERATION.discriminant() + 1};
    // Deprecated some pitch/roll properties in CharacterMovementComponent
    static constexpr ct CHARACTER_MOVEMENT_DEPRECATE_PITCH_ROLL{CAMERA_ACTOR_USING_CAMERA_COMPONENT.discriminant() + 1};
    // Rebuild texture streaming data on load for uncooked builds
    static constexpr ct REBUILD_TEXTURE_STREAMING_DATA_ON_LOAD{CHARACTER_MOVEMENT_DEPRECATE_PITCH_ROLL.discriminant() + 1};
    // Add support for 32 bit index buffers for static meshes.
    static constexpr ct SUPPORT_32BIT_STATIC_MESH_INDICES{REBUILD_TEXTURE_STREAMING_DATA_ON_LOAD.discriminant() + 1};
    // Added streaming install ChunkID to AssetData and UPackage
    static constexpr ct ADDED_CHUNKID_TO_ASSETDATA_AND_UPACKAGE{SUPPORT_32BIT_STATIC_MESH_INDICES.discriminant() + 1};
    // Add flag to control whether Character blueprints receive default movement bindings.
    static constexpr ct CHARACTER_DEFAULT_MOVEMENT_BINDINGS{ADDED_CHUNKID_TO_ASSETDATA_AND_UPACKAGE.discriminant() + 1};
    // APEX Clothing LOD Info
    static constexpr ct APEX_CLOTH_LOD{CHARACTER_DEFAULT_MOVEMENT_BINDINGS.discriminant() + 1};
    // Added atmospheric fog texture data to be general
    static constexpr ct ATMOSPHERIC_FOG_CACHE_DATA{APEX_CLOTH_LOD.discriminant() + 1};
    // Arrays serialize their inner's tags
    static constexpr ct ARRAY_PROPERTY_INNER_TAGS{ATMOSPHERIC_FOG_CACHE_DATA.discriminant() + 1};
    // Skeletal mesh index data is kept in memory in game to support mesh merging.
    static constexpr ct KEEP_SKEL_MESH_INDEX_DATA{ARRAY_PROPERTY_INNER_TAGS.discriminant() + 1};
    // Added compatibility for the body instance collision change
    static constexpr ct BODYSETUP_COLLISION_CONVERSION{KEEP_SKEL_MESH_INDEX_DATA.discriminant() + 1};
    // Reflection capture cooking
    static constexpr ct REFLECTION_CAPTURE_COOKING{BODYSETUP_COLLISION_CONVERSION.discriminant() + 1};
    // Removal of DynamicTriggerVolume, DynamicBlockingVolume, DynamicPhysicsVolume
    static constexpr ct REMOVE_DYNAMIC_VOLUME_CLASSES{REFLECTION_CAPTURE_COOKING.discriminant() + 1};
    // Store an additional flag in the BodySetup to indicate whether there is any cooked data to load
    static constexpr ct STORE_HASCOOKEDDATA_FOR_BODYSETUP{REMOVE_DYNAMIC_VOLUME_CLASSES.discriminant() + 1};
    // Changed name of RefractionBias to RefractionDepthBias.
    static constexpr ct REFRACTION_BIAS_TO_REFRACTION_DEPTH_BIAS{STORE_HASCOOKEDDATA_FOR_BODYSETUP.discriminant() + 1};
    // Removal of SkeletalPhysicsActor
    static constexpr ct REMOVE_SKELETALPHYSICSACTOR{REFRACTION_BIAS_TO_REFRACTION_DEPTH_BIAS.discriminant() + 1};
    // PlayerController rotation input refactor
    static constexpr ct PC_ROTATION_INPUT_REFACTOR{REMOVE_SKELETALPHYSICSACTOR.discriminant() + 1};
    // Landscape Platform Data cooking
    static constexpr ct LANDSCAPE_PLATFORMDATA_COOKING{PC_ROTATION_INPUT_REFACTOR.discriminant() + 1};
    // Added call for linking classes in CreateExport to ensure memory is initialized properly
    static constexpr ct CREATEEXPORTS_CLASS_LINKING_FOR_BLUEPRINTS{LANDSCAPE_PLATFORMDATA_COOKING.discriminant() + 1};
    // Remove native component nodes from the blueprint SimpleConstructionScript
    static constexpr ct REMOVE_NATIVE_COMPONENTS_FROM_BLUEPRINT_SCS{CREATEEXPORTS_CLASS_LINKING_FOR_BLUEPRINTS.discriminant() + 1};
    // Removal of Single Node Instance
    static constexpr ct REMOVE_SINGLENODEINSTANCE{REMOVE_NATIVE_COMPONENTS_FROM_BLUEPRINT_SCS.discriminant() + 1};
    // Character movement braking changes
    static constexpr ct CHARACTER_BRAKING_REFACTOR{REMOVE_SINGLENODEINSTANCE.discriminant() + 1};
    // Supported low quality lightmaps in volume samples
    static constexpr ct VOLUME_SAMPLE_LOW_QUALITY_SUPPORT{CHARACTER_BRAKING_REFACTOR.discriminant() + 1};
    // Split bEnableTouchEvents out from bEnableClickEvents
    static constexpr ct SPLIT_TOUCH_AND_CLICK_ENABLES{VOLUME_SAMPLE_LOW_QUALITY_SUPPORT.discriminant() + 1};
    // Health/Death refactor
    static constexpr ct HEALTH_DEATH_REFACTOR{SPLIT_TOUCH_AND_CLICK_ENABLES.discriminant() + 1};
    // Moving USoundNodeEnveloper from UDistributionFloatConstantCurve to FRichCurve
    static constexpr ct SOUND_NODE_ENVELOPER_CURVE_CHANGE{HEALTH_DEATH_REFACTOR.discriminant() + 1};
    // Moved SourceRadius to UPointLightComponent
    static constexpr ct POINT_LIGHT_SOURCE_RADIUS{SOUND_NODE_ENVELOPER_CURVE_CHANGE.discriminant() + 1};
    // Scene capture actors based on camera actors.
    static constexpr ct SCENE_CAPTURE_CAMERA_CHANGE{POINT_LIGHT_SOURCE_RADIUS.discriminant() + 1};
    // Moving SkeletalMesh shadow casting flag from LoD details to material
    static constexpr ct MOVE_SKELETALMESH_SHADOWCASTING{SCENE_CAPTURE_CAMERA_CHANGE.discriminant() + 1};
    // Changing bytecode operators for creating arrays
    static constexpr ct CHANGE_SETARRAY_BYTECODE{MOVE_SKELETALMESH_SHADOWCASTING.discriminant() + 1};
    // Material Instances overriding base material properties.
    static constexpr ct MATERIAL_INSTANCE_BASE_PROPERTY_OVERRIDES{CHANGE_SETARRAY_BYTECODE.discriminant() + 1};
    // Combined top/bottom lightmap textures
    static constexpr ct COMBINED_LIGHTMAP_TEXTURES{MATERIAL_INSTANCE_BASE_PROPERTY_OVERRIDES.discriminant() + 1};
    // Forced material lightmass guids to be regenerated
    static constexpr ct BUMPED_MATERIAL_EXPORT_GUIDS{COMBINED_LIGHTMAP_TEXTURES.discriminant() + 1};
    // Allow overriding of parent class input bindings
    static constexpr ct BLUEPRINT_INPUT_BINDING_OVERRIDES{BUMPED_MATERIAL_EXPORT_GUIDS.discriminant() + 1};
    // Fix up convex invalid transform
    static constexpr ct FIXUP_BODYSETUP_INVALID_CONVEX_TRANSFORM{BLUEPRINT_INPUT_BINDING_OVERRIDES.discriminant() + 1};
    // Fix up scale of physics stiffness and damping value
    static constexpr ct FIXUP_STIFFNESS_AND_DAMPING_SCALE{FIXUP_BODYSETUP_INVALID_CONVEX_TRANSFORM.discriminant() + 1};
    // Convert USkeleton and FBoneContrainer to using FReferenceSkeleton.
    static constexpr ct REFERENCE_SKELETON_REFACTOR{FIXUP_STIFFNESS_AND_DAMPING_SCALE.discriminant() + 1};
    // Adding references to variable, function, and macro nodes to be able to update to renamed values
    static constexpr ct K2NODE_REFERENCEGUIDS{REFERENCE_SKELETON_REFACTOR.discriminant() + 1};
    // Fix up the 0th bone's parent bone index.
    static constexpr ct FIXUP_ROOTBONE_PARENT{K2NODE_REFERENCEGUIDS.discriminant() + 1};
    //Allow setting of TextRenderComponents size in world space.
    static constexpr ct TEXT_RENDER_COMPONENTS_WORLD_SPACE_SIZING{FIXUP_ROOTBONE_PARENT.discriminant() + 1};
    // Material Instances overriding base material properties #2.
    static constexpr ct MATERIAL_INSTANCE_BASE_PROPERTY_OVERRIDES_PHASE_2{TEXT_RENDER_COMPONENTS_WORLD_SPACE_SIZING.discriminant() + 1};
    // CLASS_Placeable becomes CLASS_NotPlaceable
    static constexpr ct CLASS_NOTPLACEABLE_ADDED{MATERIAL_INSTANCE_BASE_PROPERTY_OVERRIDES_PHASE_2.discriminant() + 1};
    // Added LOD info list to a world tile description
    static constexpr ct WORLD_LEVEL_INFO_LOD_LIST{CLASS_NOTPLACEABLE_ADDED.discriminant() + 1};
    // CharacterMovement variable naming refactor
    static constexpr ct CHARACTER_MOVEMENT_VARIABLE_RENAMING_1{WORLD_LEVEL_INFO_LOD_LIST.discriminant() + 1};
    // FName properties containing sound names converted to FSlateSound properties
    static constexpr ct FSLATESOUND_CONVERSION{CHARACTER_MOVEMENT_VARIABLE_RENAMING_1.discriminant() + 1};
    // Added ZOrder to a world tile description
    static constexpr ct WORLD_LEVEL_INFO_ZORDER{FSLATESOUND_CONVERSION.discriminant() + 1};
    // Added flagging of localization gather requirement to packages
    static constexpr ct PACKAGE_REQUIRES_LOCALIZATION_GATHER_FLAGGING{WORLD_LEVEL_INFO_ZORDER.discriminant() + 1};
    // Preventing Blueprint Actor variables from having default values
    static constexpr ct BP_ACTOR_VARIABLE_DEFAULT_PREVENTING{PACKAGE_REQUIRES_LOCALIZATION_GATHER_FLAGGING.discriminant() + 1};
    // Preventing Blueprint Actor variables from having default values
    static constexpr ct TEST_ANIMCOMP_CHANGE{BP_ACTOR_VARIABLE_DEFAULT_PREVENTING.discriminant() + 1};
    // Class as primary asset, name convention changed
    static constexpr ct EDITORONLY_BLUEPRINTS{TEST_ANIMCOMP_CHANGE.discriminant() + 1};
    // Custom serialization for FEdGraphPinType
    static constexpr ct EDGRAPHPINTYPE_SERIALIZATION{EDITORONLY_BLUEPRINTS.discriminant() + 1};
    // Stop generating 'mirrored' cooked mesh for Brush and Model components
    static constexpr ct NO_MIRROR_BRUSH_MODEL_COLLISION{EDGRAPHPINTYPE_SERIALIZATION.discriminant() + 1};
    // Changed ChunkID to be an array of IDs.
    static constexpr ct CHANGED_CHUNKID_TO_BE_AN_ARRAY_OF_CHUNKIDS{NO_MIRROR_BRUSH_MODEL_COLLISION.discriminant() + 1};
    // Worlds have been renamed from "TheWorld" to be named after the package containing them
    static constexpr ct WORLD_NAMED_AFTER_PACKAGE{CHANGED_CHUNKID_TO_BE_AN_ARRAY_OF_CHUNKIDS.discriminant() + 1};
    // Added sky light component
    static constexpr ct SKY_LIGHT_COMPONENT{WORLD_NAMED_AFTER_PACKAGE.discriminant() + 1};
    // Added Enable distance streaming flag to FWorldTileLayer
    static constexpr ct WORLD_LAYER_ENABLE_DISTANCE_STREAMING{SKY_LIGHT_COMPONENT.discriminant() + 1};
    // Remove visibility/zone information from UModel
    static constexpr ct REMOVE_ZONES_FROM_MODEL{WORLD_LAYER_ENABLE_DISTANCE_STREAMING.discriminant() + 1};
    // Fix base pose serialization
    static constexpr ct FIX_ANIMATIONBASEPOSE_SERIALIZATION{REMOVE_ZONES_FROM_MODEL.discriminant() + 1};
    // Support for up to 8 skinning influences per vertex on skeletal meshes (on non-gpu vertices)
    static constexpr ct SUPPORT_8_BONE_INFLUENCES_SKELETAL_MESHES{FIX_ANIMATIONBASEPOSE_SERIALIZATION.discriminant() + 1};
    // Add explicit bOverrideGravity to world settings
    static constexpr ct ADD_OVERRIDE_GRAVITY_FLAG{SUPPORT_8_BONE_INFLUENCES_SKELETAL_MESHES.discriminant() + 1};
    // Support for up to 8 skinning influences per vertex on skeletal meshes (on gpu vertices)
    static constexpr ct SUPPORT_GPUSKINNING_8_BONE_INFLUENCES{ADD_OVERRIDE_GRAVITY_FLAG.discriminant() + 1};
    // Supporting nonuniform scale animation
    static constexpr ct ANIM_SUPPORT_NONUNIFORM_SCALE_ANIMATION{SUPPORT_GPUSKINNING_8_BONE_INFLUENCES.discriminant() + 1};
    // Engine version is stored as a FEngineVersion object rather than changelist number
    static constexpr ct ENGINE_VERSION_OBJECT{ANIM_SUPPORT_NONUNIFORM_SCALE_ANIMATION.discriminant() + 1};
    // World assets now have RF_Public
    static constexpr ct PUBLIC_WORLDS{ENGINE_VERSION_OBJECT.discriminant() + 1};
    // Skeleton Guid
    static constexpr ct SKELETON_GUID_SERIALIZATION{PUBLIC_WORLDS.discriminant() + 1};
    // Character movement WalkableFloor refactor
    static constexpr ct CHARACTER_MOVEMENT_WALKABLE_FLOOR_REFACTOR{SKELETON_GUID_SERIALIZATION.discriminant() + 1};
    // Lights default to inverse squared
    static constexpr ct INVERSE_SQUARED_LIGHTS_DEFAULT{CHARACTER_MOVEMENT_WALKABLE_FLOOR_REFACTOR.discriminant() + 1};
    // Disabled SCRIPT_LIMIT_BYTECODE_TO_64KB
    static constexpr ct DISABLED_SCRIPT_LIMIT_BYTECODE{INVERSE_SQUARED_LIGHTS_DEFAULT.discriminant() + 1};
    // Made remote role private, exposed bReplicates
    static constexpr ct PRIVATE_REMOTE_ROLE{DISABLED_SCRIPT_LIMIT_BYTECODE.discriminant() + 1};
    // Fix up old foliage components to have static mobility (superseded by FOLIAGE_MOVABLE_MOBILITY)
    static constexpr ct FOLIAGE_STATIC_MOBILITY{PRIVATE_REMOTE_ROLE.discriminant() + 1};
    // Change BuildScale from a float to a vector
    static constexpr ct BUILD_SCALE_VECTOR{FOLIAGE_STATIC_MOBILITY.discriminant() + 1};
    // After implementing foliage collision, need to disable collision on old foliage instances
    static constexpr ct FOLIAGE_COLLISION{BUILD_SCALE_VECTOR.discriminant() + 1};
    // Added sky bent normal to indirect lighting cache
    static constexpr ct SKY_BENT_NORMAL{FOLIAGE_COLLISION.discriminant() + 1};
    // Added cooking for landscape collision data
    static constexpr ct LANDSCAPE_COLLISION_DATA_COOKING{SKY_BENT_NORMAL.discriminant() + 1};
    // Convert CPU tangent Z delta to vector from PackedNormal since we don't get any benefit other than memory
    // we still convert all to FVector in CPU time whenever any calculation
    static constexpr ct MORPHTARGET_CPU_TANGENTZDELTA_FORMATCHANGE{LANDSCAPE_COLLISION_DATA_COOKING.discriminant() + 1};
    // Soft constraint limits will implicitly use the mass of the bodies
    static constexpr ct SOFT_CONSTRAINTS_USE_MASS{MORPHTARGET_CPU_TANGENTZDELTA_FORMATCHANGE.discriminant() + 1};
    // Reflection capture data saved in packages
    static constexpr ct REFLECTION_DATA_IN_PACKAGES{SOFT_CONSTRAINTS_USE_MASS.discriminant() + 1};
    // Fix up old foliage components to have movable mobility (superseded by FOLIAGE_STATIC_LIGHTING_SUPPORT)
    static constexpr ct FOLIAGE_MOVABLE_MOBILITY{REFLECTION_DATA_IN_PACKAGES.discriminant() + 1};
    // Undo BreakMaterialAttributes changes as it broke old content
    static constexpr ct UNDO_BREAK_MATERIALATTRIBUTES_CHANGE{FOLIAGE_MOVABLE_MOBILITY.discriminant() + 1};
    // Now Default custom profile name isn't NONE anymore due to copy/paste not working properly with it
    static constexpr ct ADD_CUSTOMPROFILENAME_CHANGE{UNDO_BREAK_MATERIALATTRIBUTES_CHANGE.discriminant() + 1};
    // Permanently flip and scale material expression coordinates
    static constexpr ct FLIP_MATERIAL_COORDS{ADD_CUSTOMPROFILENAME_CHANGE.discriminant() + 1};
    // PinSubCategoryMemberReference added to FEdGraphPinType
    static constexpr ct MEMBERREFERENCE_IN_PINTYPE{FLIP_MATERIAL_COORDS.discriminant() + 1};
    // Vehicles use Nm for Torque instead of cm and RPM instead of rad/s
    static constexpr ct VEHICLES_UNIT_CHANGE{MEMBERREFERENCE_IN_PINTYPE.discriminant() + 1};
    // removes NANs from all animations when loaded
    // now importing should detect NaNs, so we should not have NaNs in source data
    static constexpr ct ANIMATION_REMOVE_NANS{VEHICLES_UNIT_CHANGE.discriminant() + 1};
    // Change skeleton preview attached assets property type
    static constexpr ct SKELETON_ASSET_PROPERTY_TYPE_CHANGE{ANIMATION_REMOVE_NANS.discriminant() + 1};
    // Fix some blueprint variables that have the CPF_DisableEditOnTemplate flag set
    // when they shouldn't
    static constexpr ct FIX_BLUEPRINT_VARIABLE_FLAGS{SKELETON_ASSET_PROPERTY_TYPE_CHANGE.discriminant() + 1};
    // Vehicles use Nm for Torque instead of cm and RPM instead of rad/s part two (missed conversion for some variables
    static constexpr ct VEHICLES_UNIT_CHANGE2{FIX_BLUEPRINT_VARIABLE_FLAGS.discriminant() + 1};
    // Changed order of interface class serialization
    static constexpr ct UCLASS_SERIALIZE_INTERFACES_AFTER_LINKING{VEHICLES_UNIT_CHANGE2.discriminant() + 1};
    // Change from LOD distances to display factors
    static constexpr ct STATIC_MESH_SCREEN_SIZE_LODS{UCLASS_SERIALIZE_INTERFACES_AFTER_LINKING.discriminant() + 1};
    // Requires test of material coords to ensure they're saved correctly
    static constexpr ct FIX_MATERIAL_COORDS{STATIC_MESH_SCREEN_SIZE_LODS.discriminant() + 1};
    // Changed SpeedTree wind presets to v7
    static constexpr ct SPEEDTREE_WIND_V7{FIX_MATERIAL_COORDS.discriminant() + 1};
    // NeedsLoadForEditorGame added
    static constexpr ct LOAD_FOR_EDITOR_GAME{SPEEDTREE_WIND_V7.discriminant() + 1};
    // Manual serialization of FRichCurveKey to save space
    static constexpr ct SERIALIZE_RICH_CURVE_KEY{LOAD_FOR_EDITOR_GAME.discriminant() + 1};
    // Change the outer of ULandscapeMaterialInstanceConstants and Landscape-related textures to the level in which they reside
    static constexpr ct MOVE_LANDSCAPE_MICS_AND_TEXTURES_WITHIN_LEVEL{SERIALIZE_RICH_CURVE_KEY.discriminant() + 1};
    // FTexts have creation history data, removed Key, Namespaces, and SourceString
    static constexpr ct FTEXT_HISTORY{MOVE_LANDSCAPE_MICS_AND_TEXTURES_WITHIN_LEVEL.discriminant() + 1};
    // Shift comments to the left to contain expressions properly
    static constexpr ct FIX_MATERIAL_COMMENTS{FTEXT_HISTORY.discriminant() + 1};
    // Bone names stored as FName means that we can't guarantee the correct case on export, now we store a separate string for export purposes only
    static constexpr ct STORE_BONE_EXPORT_NAMES{FIX_MATERIAL_COMMENTS.discriminant() + 1};
    // changed mesh emitter initial orientation to distribution
    static constexpr ct MESH_EMITTER_INITIAL_ORIENTATION_DISTRIBUTION{STORE_BONE_EXPORT_NAMES.discriminant() + 1};
    // Foliage on blueprints causes crashes
    static constexpr ct DISALLOW_FOLIAGE_ON_BLUEPRINTS{MESH_EMITTER_INITIAL_ORIENTATION_DISTRIBUTION.discriminant() + 1};
    // change motors to use revolutions per second instead of rads/second
    static constexpr ct FIXUP_MOTOR_UNITS{DISALLOW_FOLIAGE_ON_BLUEPRINTS.discriminant() + 1};
    // deprecated MovementComponent functions including "ModifiedMaxSpeed" et al
    static constexpr ct DEPRECATED_MOVEMENTCOMPONENT_MODIFIED_SPEEDS{FIXUP_MOTOR_UNITS.discriminant() + 1};
    // rename CanBeCharacterBase
    static constexpr ct RENAME_CANBECHARACTERBASE{DEPRECATED_MOVEMENTCOMPONENT_MODIFIED_SPEEDS.discriminant() + 1};
    // Change GameplayTagContainers to have FGameplayTags instead of FNames; Required to fix-up native serialization
    static constexpr ct GAMEPLAY_TAG_CONTAINER_TAG_TYPE_CHANGE{RENAME_CANBECHARACTERBASE.discriminant() + 1};
    // Change from UInstancedFoliageSettings to UFoliageType, and change the api from being keyed on UStaticMesh* to UFoliageType*
    static constexpr ct FOLIAGE_SETTINGS_TYPE{GAMEPLAY_TAG_CONTAINER_TAG_TYPE_CHANGE.discriminant() + 1};
    // Lights serialize static shadow depth maps
    static constexpr ct STATIC_SHADOW_DEPTH_MAPS{FOLIAGE_SETTINGS_TYPE.discriminant() + 1};
    // Add RF_Transactional to data assets, fixing undo problems when editing them
    static constexpr ct ADD_TRANSACTIONAL_TO_DATA_ASSETS{STATIC_SHADOW_DEPTH_MAPS.discriminant() + 1};
    // Change LB_AlphaBlend to LB_WeightBlend in ELandscapeLayerBlendType
    static constexpr ct ADD_LB_WEIGHTBLEND{ADD_TRANSACTIONAL_TO_DATA_ASSETS.discriminant() + 1};
    // Add root component to an foliage actor, all foliage cluster components will be attached to a root
    static constexpr ct ADD_ROOTCOMPONENT_TO_FOLIAGEACTOR{ADD_LB_WEIGHTBLEND.discriminant() + 1};
    // FMaterialInstanceBasePropertyOverrides didn't use proper UObject serialize
    static constexpr ct FIX_MATERIAL_PROPERTY_OVERRIDE_SERIALIZE{ADD_ROOTCOMPONENT_TO_FOLIAGEACTOR.discriminant() + 1};
    // Addition of linear color sampler. color sample type is changed to linear sampler if source texture !sRGB
    static constexpr ct ADD_LINEAR_COLOR_SAMPLER{FIX_MATERIAL_PROPERTY_OVERRIDE_SERIALIZE.discriminant() + 1};
    // Added StringAssetReferencesMap to support renames of FStringAssetReference properties.
    static constexpr ct ADD_STRING_ASSET_REFERENCES_MAP{ADD_LINEAR_COLOR_SAMPLER.discriminant() + 1};
    // Apply scale from SCS RootComponent details in the Blueprint Editor to new actor instances at construction time
    static constexpr ct BLUEPRINT_USE_SCS_ROOTCOMPONENT_SCALE{ADD_STRING_ASSET_REFERENCES_MAP.discriminant() + 1};
    // Changed level streaming to have a linear color since the visualization doesn't gamma correct.
    static constexpr ct LEVEL_STREAMING_DRAW_COLOR_TYPE_CHANGE{BLUEPRINT_USE_SCS_ROOTCOMPONENT_SCALE.discriminant() + 1};
    // Cleared end triggers from non-state anim notifies
    static constexpr ct CLEAR_NOTIFY_TRIGGERS{LEVEL_STREAMING_DRAW_COLOR_TYPE_CHANGE.discriminant() + 1};
    // Convert old curve names stored in anim assets into skeleton smartnames
    static constexpr ct SKELETON_ADD_SMARTNAMES{CLEAR_NOTIFY_TRIGGERS.discriminant() + 1};
    // Added the currency code field to FTextHistory_AsCurrency
    static constexpr ct ADDED_CURRENCY_CODE_TO_FTEXT{SKELETON_ADD_SMARTNAMES.discriminant() + 1};
    // Added support for C++11 enum classes
    static constexpr ct ENUM_CLASS_SUPPORT{ADDED_CURRENCY_CODE_TO_FTEXT.discriminant() + 1};
    // Fixup widget animation class
    static constexpr ct FIXUP_WIDGET_ANIMATION_CLASS{ENUM_CLASS_SUPPORT.discriminant() + 1};
    // USoundWave objects now contain details about compression scheme used.
    static constexpr ct SOUND_COMPRESSION_TYPE_ADDED{FIXUP_WIDGET_ANIMATION_CLASS.discriminant() + 1};
    // Bodies will automatically weld when attached
    static constexpr ct AUTO_WELDING{SOUND_COMPRESSION_TYPE_ADDED.discriminant() + 1};
    // Rename UCharacterMovementComponent::bCrouchMovesCharacterDown
    static constexpr ct RENAME_CROUCHMOVESCHARACTERDOWN{AUTO_WELDING.discriminant() + 1};
    // Lightmap parameters in FMeshBuildSettings
    static constexpr ct LIGHTMAP_MESH_BUILD_SETTINGS{RENAME_CROUCHMOVESCHARACTERDOWN.discriminant() + 1};
    // Rename SM3 to ES3_1 and updates featurelevel material node selector
    static constexpr ct RENAME_SM3_TO_ES3_1{LIGHTMAP_MESH_BUILD_SETTINGS.discriminant() + 1};
    // Deprecated separate style assets for use in UMG
    static constexpr ct DEPRECATE_UMG_STYLE_ASSETS{RENAME_SM3_TO_ES3_1.discriminant() + 1};
    // Duplicating Blueprints will regenerate NodeGuids after this version
    static constexpr ct POST_DUPLICATE_NODE_GUID{DEPRECATE_UMG_STYLE_ASSETS.discriminant() + 1};
    // Rename USpringArmComponent::bUseControllerViewRotation to bUsePawnViewRotation,
    // Rename UCameraComponent::bUseControllerViewRotation to bUsePawnViewRotation (and change the default value)
    static constexpr ct RENAME_CAMERA_COMPONENT_VIEW_ROTATION{POST_DUPLICATE_NODE_GUID.discriminant() + 1};
    // Changed FName to be case preserving
    static constexpr ct CASE_PRESERVING_FNAME{RENAME_CAMERA_COMPONENT_VIEW_ROTATION.discriminant() + 1};
    // Rename USpringArmComponent::bUsePawnViewRotation to bUsePawnControlRotation
    // Rename UCameraComponent::bUsePawnViewRotation to bUsePawnControlRotation
    static constexpr ct RENAME_CAMERA_COMPONENT_CONTROL_ROTATION{CASE_PRESERVING_FNAME.discriminant() + 1};
    // Fix bad refraction material attribute masks
    static constexpr ct FIX_REFRACTION_INPUT_MASKING{RENAME_CAMERA_COMPONENT_CONTROL_ROTATION.discriminant() + 1};
    // A global spawn rate for emitters.
    static constexpr ct GLOBAL_EMITTER_SPAWN_RATE_SCALE{FIX_REFRACTION_INPUT_MASKING.discriminant() + 1};
    // Cleanup destructible mesh settings
    static constexpr ct CLEAN_DESTRUCTIBLE_SETTINGS{GLOBAL_EMITTER_SPAWN_RATE_SCALE.discriminant() + 1};
    // CharacterMovementComponent refactor of AdjustUpperHemisphereImpact and deprecation of some associated vars.
    static constexpr ct CHARACTER_MOVEMENT_UPPER_IMPACT_BEHAVIOR{CLEAN_DESTRUCTIBLE_SETTINGS.discriminant() + 1};
    // Changed Blueprint math equality functions for vectors and rotators to operate as a "nearly" equals rather than "exact"
    static constexpr ct BP_MATH_VECTOR_EQUALITY_USES_EPSILON{CHARACTER_MOVEMENT_UPPER_IMPACT_BEHAVIOR.discriminant() + 1};
    // Static lighting support was re-added to foliage, and mobility was returned to static
    static constexpr ct FOLIAGE_STATIC_LIGHTING_SUPPORT{BP_MATH_VECTOR_EQUALITY_USES_EPSILON.discriminant() + 1};
    // Added composite fonts to Slate font info
    static constexpr ct SLATE_COMPOSITE_FONTS{FOLIAGE_STATIC_LIGHTING_SUPPORT.discriminant() + 1};
    // Remove UDEPRECATED_SaveGameSummary, required for UWorld::Serialize
    static constexpr ct REMOVE_SAVEGAMESUMMARY{SLATE_COMPOSITE_FONTS.discriminant() + 1};

    //Remove bodyseutp serialization from skeletal mesh component
    static constexpr ct REMOVE_SKELETALMESH_COMPONENT_BODYSETUP_SERIALIZATION{REMOVE_SAVEGAMESUMMARY.discriminant() + 1};
    // Made Slate font data use bulk data to store the embedded font data
    static constexpr ct SLATE_BULK_FONT_DATA{REMOVE_SKELETALMESH_COMPONENT_BODYSETUP_SERIALIZATION.discriminant() + 1};
    // Add new friction behavior in ProjectileMovementComponent.
    static constexpr ct ADD_PROJECTILE_FRICTION_BEHAVIOR{SLATE_BULK_FONT_DATA.discriminant() + 1};
    // Add axis settings enum to MovementComponent.
    static constexpr ct MOVEMENTCOMPONENT_AXIS_SETTINGS{ADD_PROJECTILE_FRICTION_BEHAVIOR.discriminant() + 1};
    // Switch to new interactive comments, requires boundry conversion to preserve previous states
    static constexpr ct GRAPH_INTERACTIVE_COMMENTBUBBLES{MOVEMENTCOMPONENT_AXIS_SETTINGS.discriminant() + 1};
    // Landscape serializes physical materials for collision objects
    static constexpr ct LANDSCAPE_SERIALIZE_PHYSICS_MATERIALS{GRAPH_INTERACTIVE_COMMENTBUBBLES.discriminant() + 1};
    // Rename Visiblity on widgets to Visibility
    static constexpr ct RENAME_WIDGET_VISIBILITY{LANDSCAPE_SERIALIZE_PHYSICS_MATERIALS.discriminant() + 1};
    // add track curves for animation
    static constexpr ct ANIMATION_ADD_TRACKCURVES{RENAME_WIDGET_VISIBILITY.discriminant() + 1};
    // Removed BranchingPoints from AnimMontages and converted them to regular AnimNotifies.
    static constexpr ct MONTAGE_BRANCHING_POINT_REMOVAL{ANIMATION_ADD_TRACKCURVES.discriminant() + 1};
    // Enforce const-correctness in Blueprint implementations of native C++ const class methods
    static constexpr ct BLUEPRINT_ENFORCE_CONST_IN_FUNCTION_OVERRIDES{MONTAGE_BRANCHING_POINT_REMOVAL.discriminant() + 1};
    // Added pivot to widget components, need to load old versions as a 0,0 pivot, new default is 0.5,0.5
    static constexpr ct ADD_PIVOT_TO_WIDGET_COMPONENT{BLUEPRINT_ENFORCE_CONST_IN_FUNCTION_OVERRIDES.discriminant() + 1};
    // Added finer control over when AI Pawns are automatically possessed. Also renamed Pawn.AutoPossess to Pawn.AutoPossessPlayer indicate this was a setting for players and not AI.
    static constexpr ct PAWN_AUTO_POSSESS_AI{ADD_PIVOT_TO_WIDGET_COMPONENT.discriminant() + 1};
    // Added serialization of timezone to FTextHistory for AsDate operations.
    static constexpr ct FTEXT_HISTORY_DATE_TIMEZONE{PAWN_AUTO_POSSESS_AI.discriminant() + 1};
    // Sort ActiveBoneIndices on lods so that we can avoid doing it at run time
    static constexpr ct SORT_ACTIVE_BONE_INDICES{FTEXT_HISTORY_DATE_TIMEZONE.discriminant() + 1};
    // Added per-frame material uniform expressions
    static constexpr ct PERFRAME_MATERIAL_UNIFORM_EXPRESSIONS{SORT_ACTIVE_BONE_INDICES.discriminant() + 1};
    // Make MikkTSpace the default tangent space calculation method for static meshes.
    static constexpr ct MIKKTSPACE_IS_DEFAULT{PERFRAME_MATERIAL_UNIFORM_EXPRESSIONS.discriminant() + 1};
    // Only applies to cooked files, grass cooking support.
    static constexpr ct LANDSCAPE_GRASS_COOKING{MIKKTSPACE_IS_DEFAULT.discriminant() + 1};
    // Fixed code for using the bOrientMeshEmitters property.
    static constexpr ct FIX_SKEL_VERT_ORIENT_MESH_PARTICLES{LANDSCAPE_GRASS_COOKING.discriminant() + 1};
    // Do not change landscape section offset on load under world composition
    static constexpr ct LANDSCAPE_STATIC_SECTION_OFFSET{FIX_SKEL_VERT_ORIENT_MESH_PARTICLES.discriminant() + 1};
    // New options for navigation data runtime generation (static, modifiers only, dynamic)
    static constexpr ct ADD_MODIFIERS_RUNTIME_GENERATION{LANDSCAPE_STATIC_SECTION_OFFSET.discriminant() + 1};
    // Tidied up material's handling of masked blend mode.
    static constexpr ct MATERIAL_MASKED_BLENDMODE_TIDY{ADD_MODIFIERS_RUNTIME_GENERATION.discriminant() + 1};
    // Original version of MERGED_ADD_MODIFIERS_RUNTIME_GENERATION_TO_4_7; renumbered to prevent blocking promotion in main.
    static constexpr ct MERGED_ADD_MODIFIERS_RUNTIME_GENERATION_TO_4_7_DEPRECATED{MATERIAL_MASKED_BLENDMODE_TIDY.discriminant() + 1};
    // Original version of AFTER_MERGED_ADD_MODIFIERS_RUNTIME_GENERATION_TO_4_7; renumbered to prevent blocking promotion in main.
    static constexpr ct AFTER_MERGED_ADD_MODIFIERS_RUNTIME_GENERATION_TO_4_7_DEPRECATED{MERGED_ADD_MODIFIERS_RUNTIME_GENERATION_TO_4_7_DEPRECATED.discriminant() + 1};
    // After merging ADD_MODIFIERS_RUNTIME_GENERATION into 4.7 branch
    static constexpr ct MERGED_ADD_MODIFIERS_RUNTIME_GENERATION_TO_4_7{AFTER_MERGED_ADD_MODIFIERS_RUNTIME_GENERATION_TO_4_7_DEPRECATED.discriminant() + 1};
    // After merging ADD_MODIFIERS_RUNTIME_GENERATION into 4.7 branch
    static constexpr ct AFTER_MERGING_ADD_MODIFIERS_RUNTIME_GENERATION_TO_4_7{MERGED_ADD_MODIFIERS_RUNTIME_GENERATION_TO_4_7.discriminant() + 1};
    // Landscape grass weightmap data is now generated in the editor and serialized.
    static constexpr ct SERIALIZE_LANDSCAPE_GRASS_DATA{AFTER_MERGING_ADD_MODIFIERS_RUNTIME_GENERATION_TO_4_7.discriminant() + 1};
    // New property to optionally prevent gpu emitters clearing existing particles on Init().
    static constexpr ct OPTIONALLY_CLEAR_GPU_EMITTERS_ON_INIT{SERIALIZE_LANDSCAPE_GRASS_DATA.discriminant() + 1};
    // Also store the Material guid with the landscape grass data
    static constexpr ct SERIALIZE_LANDSCAPE_GRASS_DATA_MATERIAL_GUID{OPTIONALLY_CLEAR_GPU_EMITTERS_ON_INIT.discriminant() + 1};
    // Make sure that all template components from blueprint generated classes are flagged as public
    static constexpr ct BLUEPRINT_GENERATED_CLASS_COMPONENT_TEMPLATES_PUBLIC{SERIALIZE_LANDSCAPE_GRASS_DATA_MATERIAL_GUID.discriminant() + 1};
    // Split out creation method on ActorComponents to distinguish between native, instance, and simple or user construction script
    static constexpr ct ACTOR_COMPONENT_CREATION_METHOD{BLUEPRINT_GENERATED_CLASS_COMPONENT_TEMPLATES_PUBLIC.discriminant() + 1};
    // K2Node_Event now uses FMemberReference for handling references
    static constexpr ct K2NODE_EVENT_MEMBER_REFERENCE{ACTOR_COMPONENT_CREATION_METHOD.discriminant() + 1};
    // FPropertyTag stores GUID of struct
    static constexpr ct STRUCT_GUID_IN_PROPERTY_TAG{K2NODE_EVENT_MEMBER_REFERENCE.discriminant() + 1};
    // Remove unused UPolys from UModel cooked content
    static constexpr ct REMOVE_UNUSED_UPOLYS_FROM_UMODEL{STRUCT_GUID_IN_PROPERTY_TAG.discriminant() + 1};
    // This doesn't do anything except trigger a rebuild on HISMC cluster trees, in this case to get a good "occlusion query" level
    static constexpr ct REBUILD_HIERARCHICAL_INSTANCE_TREES{REMOVE_UNUSED_UPOLYS_FROM_UMODEL.discriminant() + 1};
    // Package summary includes an CompatibleWithEngineVersion field, separately to the version it's saved with
    static constexpr ct PACKAGE_SUMMARY_HAS_COMPATIBLE_ENGINE_VERSION{REBUILD_HIERARCHICAL_INSTANCE_TREES.discriminant() + 1};
    // Track UCS modified properties on Actor Components
    static constexpr ct TRACK_UCS_MODIFIED_PROPERTIES{PACKAGE_SUMMARY_HAS_COMPATIBLE_ENGINE_VERSION.discriminant() + 1};
    // Allowed landscape spline meshes to be stored into landscape streaming levels rather than the spline's level
    static constexpr ct LANDSCAPE_SPLINE_CROSS_LEVEL_MESHES{TRACK_UCS_MODIFIED_PROPERTIES.discriminant() + 1};
    // Deprecate the variables used for sizing in the designer on UUserWidget
    static constexpr ct DEPRECATE_USER_WIDGET_DESIGN_SIZE{LANDSCAPE_SPLINE_CROSS_LEVEL_MESHES.discriminant() + 1};
    // Make the editor views array dynamically sized
    static constexpr ct ADD_EDITOR_VIEWS{DEPRECATE_USER_WIDGET_DESIGN_SIZE.discriminant() + 1};
    // Updated foliage to work with either FoliageType assets or blueprint classes
    static constexpr ct FOLIAGE_WITH_ASSET_OR_CLASS{ADD_EDITOR_VIEWS.discriminant() + 1};
    // Allows PhysicsSerializer to serialize shapes and actors for faster load times
    static constexpr ct BODYINSTANCE_BINARY_SERIALIZATION{FOLIAGE_WITH_ASSET_OR_CLASS.discriminant() + 1};
    // Added fastcall data serialization directly in UFunction
    static constexpr ct SERIALIZE_BLUEPRINT_EVENTGRAPH_FASTCALLS_IN_UFUNCTION{BODYINSTANCE_BINARY_SERIALIZATION.discriminant() + 1};
    // Changes to USplineComponent and FInterpCurve
    static constexpr ct INTERPCURVE_SUPPORTS_LOOPING{SERIALIZE_BLUEPRINT_EVENTGRAPH_FASTCALLS_IN_UFUNCTION.discriminant() + 1};
    // Material Instances overriding base material LOD transitions
    static constexpr ct MATERIAL_INSTANCE_BASE_PROPERTY_OVERRIDES_DITHERED_LOD_TRANSITION{INTERPCURVE_SUPPORTS_LOOPING.discriminant() + 1};
    // Serialize ES2 textures separately rather than overwriting the properties used on other platforms
    static constexpr ct SERIALIZE_LANDSCAPE_ES2_TEXTURES{MATERIAL_INSTANCE_BASE_PROPERTY_OVERRIDES_DITHERED_LOD_TRANSITION.discriminant() + 1};
    // Constraint motor velocity is broken into per-component
    static constexpr ct CONSTRAINT_INSTANCE_MOTOR_FLAGS{SERIALIZE_LANDSCAPE_ES2_TEXTURES.discriminant() + 1};
    // Serialize bIsConst in FEdGraphPinType
    static constexpr ct SERIALIZE_PINTYPE_CONST{CONSTRAINT_INSTANCE_MOTOR_FLAGS.discriminant() + 1};
    // Change UMaterialFunction::LibraryCategories to LibraryCategoriesText (old assets were saved before auto-conversion of FArrayProperty was possible)
    static constexpr ct LIBRARY_CATEGORIES_AS_FTEXT{SERIALIZE_PINTYPE_CONST.discriminant() + 1};
    // Check for duplicate exports while saving packages.
    static constexpr ct SKIP_DUPLICATE_EXPORTS_ON_SAVE_PACKAGE{LIBRARY_CATEGORIES_AS_FTEXT.discriminant() + 1};
    // Pre-gathering of gatherable, localizable text in packages to optimize text gathering operation times
    static constexpr ct SERIALIZE_TEXT_IN_PACKAGES{SKIP_DUPLICATE_EXPORTS_ON_SAVE_PACKAGE.discriminant() + 1};
    // Added pivot to widget components, need to load old versions as a 0,0 pivot, new default is 0.5,0.5
    static constexpr ct ADD_BLEND_MODE_TO_WIDGET_COMPONENT{SERIALIZE_TEXT_IN_PACKAGES.discriminant() + 1};
    // Added lightmass primitive setting
    static constexpr ct NEW_LIGHTMASS_PRIMITIVE_SETTING{ADD_BLEND_MODE_TO_WIDGET_COMPONENT.discriminant() + 1};
    // Deprecate NoZSpring property on spring nodes to be replaced with TranslateZ property
    static constexpr ct REPLACE_SPRING_NOZ_PROPERTY{NEW_LIGHTMASS_PRIMITIVE_SETTING.discriminant() + 1};
    // Keep enums tight and serialize their values as pairs of FName and value. Don't insert dummy values.
    static constexpr ct TIGHTLY_PACKED_ENUMS{REPLACE_SPRING_NOZ_PROPERTY.discriminant() + 1};
    // Changed Asset import data to serialize file meta data as JSON
    static constexpr ct ASSET_IMPORT_DATA_AS_JSON{TIGHTLY_PACKED_ENUMS.discriminant() + 1};
    // Legacy gamma support for textures.
    static constexpr ct TEXTURE_LEGACY_GAMMA{ASSET_IMPORT_DATA_AS_JSON.discriminant() + 1};
    // Added WithSerializer for basic native structures like FVector, FColor etc to improve serialization performance
    static constexpr ct ADDED_NATIVE_SERIALIZATION_FOR_IMMUTABLE_STRUCTURES{TEXTURE_LEGACY_GAMMA.discriminant() + 1};
    // Deprecated attributes that override the style on UMG widgets
    static constexpr ct DEPRECATE_UMG_STYLE_OVERRIDES{ADDED_NATIVE_SERIALIZATION_FOR_IMMUTABLE_STRUCTURES.discriminant() + 1};
    // Shadowmap penumbra size stored
    static constexpr ct STATIC_SHADOWMAP_PENUMBRA_SIZE{DEPRECATE_UMG_STYLE_OVERRIDES.discriminant() + 1};
    // Fix BC on Niagara effects from the data object and dev UI changes.
    static constexpr ct NIAGARA_DATA_OBJECT_DEV_UI_FIX{STATIC_SHADOWMAP_PENUMBRA_SIZE.discriminant() + 1};
    // Fixed the default orientation of widget component so it faces down +x
    static constexpr ct FIXED_DEFAULT_ORIENTATION_OF_WIDGET_COMPONENT{NIAGARA_DATA_OBJECT_DEV_UI_FIX.discriminant() + 1};
    // Removed bUsedWithUI flag from UMaterial and replaced it with a new material domain for UI
    static constexpr ct REMOVED_MATERIAL_USED_WITH_UI_FLAG{FIXED_DEFAULT_ORIENTATION_OF_WIDGET_COMPONENT.discriminant() + 1};
    // Added braking friction separate from turning friction.
    static constexpr ct CHARACTER_MOVEMENT_ADD_BRAKING_FRICTION{REMOVED_MATERIAL_USED_WITH_UI_FLAG.discriminant() + 1};
    // Removed TTransArrays from UModel
    static constexpr ct BSP_UNDO_FIX{CHARACTER_MOVEMENT_ADD_BRAKING_FRICTION.discriminant() + 1};
    // Added default value to dynamic parameter.
    static constexpr ct DYNAMIC_PARAMETER_DEFAULT_VALUE{BSP_UNDO_FIX.discriminant() + 1};
    // Added ExtendedBounds to StaticMesh
    static constexpr ct STATIC_MESH_EXTENDED_BOUNDS{DYNAMIC_PARAMETER_DEFAULT_VALUE.discriminant() + 1};
    // Added non-linear blending to anim transitions, deprecating old types
    static constexpr ct ADDED_NON_LINEAR_TRANSITION_BLENDS{STATIC_MESH_EXTENDED_BOUNDS.discriminant() + 1};
    // AO Material Mask texture
    static constexpr ct AO_MATERIAL_MASK{ADDED_NON_LINEAR_TRANSITION_BLENDS.discriminant() + 1};
    // Replaced navigation agents selection with single structure
    static constexpr ct NAVIGATION_AGENT_SELECTOR{AO_MATERIAL_MASK.discriminant() + 1};
    // Mesh particle collisions consider particle size.
    static constexpr ct MESH_PARTICLE_COLLISIONS_CONSIDER_PARTICLE_SIZE{NAVIGATION_AGENT_SELECTOR.discriminant() + 1};
    // Adjacency buffer building no longer automatically handled based on triangle count, user-controlled
    static constexpr ct BUILD_MESH_ADJ_BUFFER_FLAG_EXPOSED{MESH_PARTICLE_COLLISIONS_CONSIDER_PARTICLE_SIZE.discriminant() + 1};
    // Change the default max angular velocity
    static constexpr ct MAX_ANGULAR_VELOCITY_DEFAULT{BUILD_MESH_ADJ_BUFFER_FLAG_EXPOSED.discriminant() + 1};
    // Build Adjacency index buffer for clothing tessellation
    static constexpr ct APEX_CLOTH_TESSELLATION{MAX_ANGULAR_VELOCITY_DEFAULT.discriminant() + 1};
    // Added DecalSize member, solved backward compatibility
    static constexpr ct DECAL_SIZE{APEX_CLOTH_TESSELLATION.discriminant() + 1};
    // Keep only package names in StringAssetReferencesMap
    static constexpr ct KEEP_ONLY_PACKAGE_NAMES_IN_STRING_ASSET_REFERENCES_MAP{DECAL_SIZE.discriminant() + 1};
    // Support sound cue not saving out editor only data
    static constexpr ct COOKED_ASSETS_IN_EDITOR_SUPPORT{KEEP_ONLY_PACKAGE_NAMES_IN_STRING_ASSET_REFERENCES_MAP.discriminant() + 1};
    // Updated dialogue wave localization gathering logic.
    static constexpr ct DIALOGUE_WAVE_NAMESPACE_AND_CONTEXT_CHANGES{COOKED_ASSETS_IN_EDITOR_SUPPORT.discriminant() + 1};
    // Renamed MakeRot MakeRotator and rearranged parameters.
    static constexpr ct MAKE_ROT_RENAME_AND_REORDER{DIALOGUE_WAVE_NAMESPACE_AND_CONTEXT_CHANGES.discriminant() + 1};
    // K2Node_Variable will properly have the VariableReference Guid set if available
    static constexpr ct K2NODE_VAR_REFERENCEGUIDS{MAKE_ROT_RENAME_AND_REORDER.discriminant() + 1};
    // Added support for sound concurrency settings structure and overrides
    static constexpr ct SOUND_CONCURRENCY_PACKAGE{K2NODE_VAR_REFERENCEGUIDS.discriminant() + 1};
    // Changing the default value for focusable user widgets to false
    static constexpr ct USERWIDGET_DEFAULT_FOCUSABLE_FALSE{SOUND_CONCURRENCY_PACKAGE.discriminant() + 1};
    // Custom event nodes implicitly set 'const' on array and non-array pass-by-reference input params
    static constexpr ct BLUEPRINT_CUSTOM_EVENT_CONST_INPUT{USERWIDGET_DEFAULT_FOCUSABLE_FALSE.discriminant() + 1};
    // Renamed HighFrequencyGain to LowPassFilterFrequency
    static constexpr ct USE_LOW_PASS_FILTER_FREQ{BLUEPRINT_CUSTOM_EVENT_CONST_INPUT.discriminant() + 1};
    // UAnimBlueprintGeneratedClass can be replaced by a dynamic class. Use TSubclassOf<UAnimInstance> instead.
    static constexpr ct NO_ANIM_BP_CLASS_IN_GAMEPLAY_CODE{USE_LOW_PASS_FILTER_FREQ.discriminant() + 1};
    // The SCS keeps a list of all nodes in its hierarchy rather than recursively building it each time it is requested
    static constexpr ct SCS_STORES_ALLNODES_ARRAY{NO_ANIM_BP_CLASS_IN_GAMEPLAY_CODE.discriminant() + 1};
    // Moved StartRange and EndRange in UFbxAnimSequenceImportData to use FInt32Interval
    static constexpr ct FBX_IMPORT_DATA_RANGE_ENCAPSULATION{SCS_STORES_ALLNODES_ARRAY.discriminant() + 1};
    // Adding a new root scene component to camera component
    static constexpr ct CAMERA_COMPONENT_ATTACH_TO_ROOT{FBX_IMPORT_DATA_RANGE_ENCAPSULATION.discriminant() + 1};
    // Updating custom material expression nodes for instanced stereo implementation
    static constexpr ct INSTANCED_STEREO_UNIFORM_UPDATE{CAMERA_COMPONENT_ATTACH_TO_ROOT.discriminant() + 1};
    // Texture streaming min and max distance to handle HLOD
    static constexpr ct STREAMABLE_TEXTURE_MIN_MAX_DISTANCE{INSTANCED_STEREO_UNIFORM_UPDATE.discriminant() + 1};
    // Fixing up invalid struct-to-struct pin connections by injecting available conversion nodes
    static constexpr ct INJECT_BLUEPRINT_STRUCT_PIN_CONVERSION_NODES{STREAMABLE_TEXTURE_MIN_MAX_DISTANCE.discriminant() + 1};
    // Saving tag data for Array Property's inner property
    static constexpr ct INNER_ARRAY_TAG_INFO{INJECT_BLUEPRINT_STRUCT_PIN_CONVERSION_NODES.discriminant() + 1};
    // Fixed duplicating slot node names in skeleton due to skeleton preload on compile
    static constexpr ct FIX_SLOT_NAME_DUPLICATION{INNER_ARRAY_TAG_INFO.discriminant() + 1};
    // Texture streaming using AABBs instead of Spheres
    static constexpr ct STREAMABLE_TEXTURE_AABB{FIX_SLOT_NAME_DUPLICATION.discriminant() + 1};
    // FPropertyTag stores GUID of property
    static constexpr ct PROPERTY_GUID_IN_PROPERTY_TAG{STREAMABLE_TEXTURE_AABB.discriminant() + 1};
    // Name table hashes are calculated and saved out rather than at load time
    static constexpr ct NAME_HASHES_SERIALIZED{PROPERTY_GUID_IN_PROPERTY_TAG.discriminant() + 1};
    // Updating custom material expression nodes for instanced stereo implementation refactor
    static constexpr ct INSTANCED_STEREO_UNIFORM_REFACTOR{NAME_HASHES_SERIALIZED.discriminant() + 1};
    // Added compression to the shader resource for memory savings
    static constexpr ct COMPRESSED_SHADER_RESOURCES{INSTANCED_STEREO_UNIFORM_REFACTOR.discriminant() + 1};
    // Cooked files contain the dependency graph for the event driven loader (the serialization is largely independent of the use of the new loader)
    static constexpr ct PRELOAD_DEPENDENCIES_IN_COOKED_EXPORTS{COMPRESSED_SHADER_RESOURCES.discriminant() + 1};
    // Cooked files contain the TemplateIndex used by the event driven loader (the serialization is largely independent of the use of the new loader, i.e. this will be null if cooking for the old loader)
    static constexpr ct TemplateIndex_IN_COOKED_EXPORTS{PRELOAD_DEPENDENCIES_IN_COOKED_EXPORTS.discriminant() + 1};
    // FPropertyTag includes contained type(s) for Set and Map properties:
    static constexpr ct PROPERTY_TAG_SET_MAP_SUPPORT{TemplateIndex_IN_COOKED_EXPORTS.discriminant() + 1};
    // Added SearchableNames to the package summary and asset registry
    static constexpr ct ADDED_SEARCHABLE_NAMES{PROPERTY_TAG_SET_MAP_SUPPORT.discriminant() + 1};
    // Increased size of SerialSize and SerialOffset in export map entries to 64 bit, allow support for bigger files
    static constexpr ct e64BIT_EXPORTMAP_SERIALSIZES{ADDED_SEARCHABLE_NAMES.discriminant() + 1};
    // Sky light stores IrradianceMap for mobile renderer.
    static constexpr ct SKYLIGHT_MOBILE_IRRADIANCE_MAP{e64BIT_EXPORTMAP_SERIALSIZES.discriminant() + 1};
    // Added flag to control sweep behavior while walking in UCharacterMovementComponent.
    static constexpr ct ADDED_SWEEP_WHILE_WALKING_FLAG{SKYLIGHT_MOBILE_IRRADIANCE_MAP.discriminant() + 1};
    // StringAssetReference changed to SoftObjectPath and swapped to serialize as a name+string instead of a string
    static constexpr ct ADDED_SOFT_OBJECT_PATH{ADDED_SWEEP_WHILE_WALKING_FLAG.discriminant() + 1};
    // Changed the source orientation of point lights to match spot lights (z axis)
    static constexpr ct POINTLIGHT_SOURCE_ORIENTATION{ADDED_SOFT_OBJECT_PATH.discriminant() + 1};
    // LocalizationId has been added to the package summary (editor-only)
    static constexpr ct ADDED_PACKAGE_SUMMARY_LOCALIZATION_ID{POINTLIGHT_SOURCE_ORIENTATION.discriminant() + 1};
    // Fixed case insensitive hashes of wide strings containing character values from 128-255
    static constexpr ct FIX_WIDE_STRING_CRC{ADDED_PACKAGE_SUMMARY_LOCALIZATION_ID.discriminant() + 1};
    // Added package owner to allow private references
    static constexpr ct ADDED_PACKAGE_OWNER{FIX_WIDE_STRING_CRC.discriminant() + 1};
    // Changed the data layout for skin weight profile data
    static constexpr ct SKINWEIGHT_PROFILE_DATA_LAYOUT_CHANGES{ADDED_PACKAGE_OWNER.discriminant() + 1};
    // Added import that can have package different than their outer
    static constexpr ct NON_OUTER_PACKAGE_IMPORT{SKINWEIGHT_PROFILE_DATA_LAYOUT_CHANGES.discriminant() + 1};
    // Added DependencyFlags to AssetRegistry
    static constexpr ct ASSETREGISTRY_DEPENDENCYFLAGS{NON_OUTER_PACKAGE_IMPORT.discriminant() + 1};
    // Fixed corrupt licensee flag in 4.26 assets
    static constexpr ct CORRECT_LICENSEE_FLAG{ASSETREGISTRY_DEPENDENCYFLAGS.discriminant() + 1};

    // -----<new versions can be added before this line>-------------------------------------------------
    // this needs to be the last line (see note below)
    static constexpr ct AUTOMATIC_VERSION_PLUS_ONE{CORRECT_LICENSEE_FLAG.discriminant() + 1};
    static constexpr ct AUTOMATIC_VERSION{AUTOMATIC_VERSION_PLUS_ONE.discriminant() - 1};
};

ENUM EUnrealEngineObjectUE3Version {
    BEGIN_VARIANT(EUnrealEngineObjectUE3Version, std::int32_t);
    DEFINE_VARIANT(raw) = 0;
    VARIANTS(EUnrealEngineObjectUE3Version, VARIANT(raw));

    using ct = detail::VersionConstant<self_t, self_storage_t>;

    explicit EUnrealEngineObjectUE3Version(self_storage_t number) : EUnrealEngineObjectUE3Version(variant_raw{number}) {}

    [[nodiscard]] self_storage_t value() const noexcept {
        return std::get<VARIANT(raw)>(__impl_storage_t()).discriminator();
    }

    static constexpr ct DETERMINE_BY_GAME{0};
    // early UE3 version not documented
    static constexpr ct Release40{40};
    static constexpr ct Release47{47};
    static constexpr ct Release50{50};
    static constexpr ct Release51{51};
    static constexpr ct Release52{52};
    static constexpr ct Release55{55};
    static constexpr ct Release57{57};
    static constexpr ct Release58{58};
    static constexpr ct Release61{61};
    static constexpr ct Release62{62};
    static constexpr ct LazyArraySkipCountChangedToSkipOffset{62}; // todo
    static constexpr ct Release64{64};
    static constexpr ct Release69{69};
    static constexpr ct DeprecatedHeritageTable{68};
    static constexpr ct PanUVRemovedFromPoly{78};
    static constexpr ct CompMipsDeprecated{84};
    static constexpr ct PlaneAddedToPoly{86};
    static constexpr ct AddedHideCategoriesToUClass{99};
    static constexpr ct LightMapIndexRemovedFromPoly{101};
    static constexpr ct LightMapScaleAddedToPoly{106};
    static constexpr ct Release119{119};
    static constexpr ct AddedCppTextToUStruct{120};
    static constexpr ct Release122{122};
    // only comments exist for these three
    // Merge in skeletal collision stuff for SVehicle support.
    static constexpr ct temp1{122};
    // removed InclusiveSphereBound from FBSPNode
    static constexpr ct temp2{123};
    // Added BoneCollisionSpheres, BoneCollisionBoxes & KPhysicsProps to USkeletalMesh (Add bBlockKarma to per-bone primitives.)
    static constexpr ct temp3{124};
    // Added BoneCollisionBoxesModels (UModels corresponding to the BoneCollisionBoxes array) (Add bBlockNonZeroExtent/bBlockZeroExtent to per-bone primitives.)
    static constexpr ct temp4{125};
    // Changed static mesh collision code (Merged k-dop static mesh collision code.)
    static constexpr ct temp5{126};
    // Static mesh collision for skeletal meshes. -pv
    static constexpr ct temp6{127};
    // added DetailMode to FDecorationLayer
    static constexpr ct temp7{128};
    // empty?
    static constexpr ct temp8{128};
    // StaticMeshActor Socket Type Added
    static constexpr ct temp9{128};
    static constexpr ct AddedIsValidToFBox{146};
    static constexpr ct MovedFriendlyNameToUFunction{160};
    static constexpr ct TextureDeprecatedFromPoly{170};
    // Deprecated FCompactIndex
    static constexpr ct DeprecatedCompactIndex{178};
    static constexpr ct AddedComponentMapToExports{178}; // needs actual version
    // Change InterpData to being a subclass of SequenceVariable attached to SeqAct_Interps
    static constexpr ct temp10{179};
    // Removed UPrimitive
    static constexpr ct DeprecatedPointer{180};
    // Store precomputed streaming data in ULevel
    static constexpr ct temp11{181};
    // Removed UStatickMesh::StreamingTextureFactor
    static constexpr ct temp12{182};
    // Changed static mesh lightmaps to be a UTexture2D and create mipmaps based on coverage
    static constexpr ct temp13{183};
    // Cleaned up the mess I created when I clobbered Scott's change in the first "183"
    static constexpr ct temp14{184};
    // Added "AutoExpandCategories" array to UClass
    static constexpr ct AddedDelegateSourceToUDelegateProperty{185};
    // Removed FDependency
    static constexpr ct DeprecatedClassDependencies{186};
    static constexpr ct DisplacedHideCategories{187}; // todo
    static constexpr ct AddedStateStackToUStateFrame{189};
    static constexpr ct PropertyFlagsSizeExpandedTo64Bits{195};
    static constexpr ct AddedComponentGuid{196};
    static constexpr ct Use64BitFlag{195};
    static constexpr ct DeprecateSkelMeshArray{202};
    static constexpr ct PackageImportsDeprecated{208};
    static constexpr ct DeprecatedShortProperties{209};
    static constexpr ct BonesAsBytes{207};
    static constexpr ct AddedComponentTemplatesToUClass{210};
    static constexpr ct DeprecatedOldLodformat{215};
    static constexpr ct AddedRawTriangles{218};
    static constexpr ct AddedArcheType{220};
    static constexpr ct AddedBulkLod{221};
    static constexpr ct AddedInterfacesFeature{222};
    static constexpr ct RefactoredPropertyTags{223};
    // lowest found version for UE3 packages
    // Removing Length, XSize, YSize and ZSize from VJointPos
    static constexpr ct REMOVE_SIZE_VJOINTPOS{224};
    // Added BackfaceShadowTexCoord to FVert.
    static constexpr ct BACKFACESHADOWTEXCOORD{225};
    // Added ThumbnailDistance to the natively serialized StaticMesh.
    static constexpr ct STATICMESH_THUMBNAIL_DISTANCE{226};
    // Converted FPoly::Vertex to a TArray.
    static constexpr ct FPOLYVERTEXARRAY{227};
    // Converted FQuantizedLightSample to use FColor instead of BYTE[4]. Needed to byte swap correctly on Xenon
    static constexpr ct QUANT_LIGHTSAMPLE_BYTE_TO_COLOR{228};
    // Low poly collision data for terrain is serialized
    static constexpr ct TERRAIN_COLLISION{229};
    // Added texture LOD groups. Version incremented to set default values.
    static constexpr ct TEXTURE_GROUPS{230};
    // Converted ULightMap1D::Scale to FLOAT[3] instead of FLinearColor
    static constexpr ct LIGHTMAP_SCALE_TO_FLOAT_ARRAY{231};
    // Added decal manager to ULevel.
    static constexpr ct ADDED_DECAL_MANAGER{232};
    // Added ParticleModuleRequired to support LOD levels in particle emitters.
    // Changed to LOD model for emitters.
    static constexpr ct CHANGE_EMITTER_TO_LODMODEL{233};
    // Changed streaming code around to split texture and sound streaming into separate arrays
    static constexpr ct SPLIT_SOUND_FROM_TEXTURE_STREAMING{234};
    // Serialize terrain patch bounds
    static constexpr ct SERIALIZE_TERRAIN_PATCHBOUNDS{235};
    // Add structures to BSP and terrain for pre-cooked Novodex collision data.
    static constexpr ct PRECOOK_PHYS_BSP_TERRAIN{236};
    // Add structures to BrushComponent for pre-cooked Novodex collision data.
    static constexpr ct PRECOOK_PHYS_BRUSHES{237};
    // Add pre-cooked static mesh data cache to ULevel
    static constexpr ct PRECOOK_PHYS_STATICMESH_CACHE{238};
    // UDecalComponent's RenderData is now serialized.
    static constexpr ct DECAL_RENDERDATA{239};
    // UDecalComponent's RenderData is now serialized as pointers.
    static constexpr ct DECAL_RENDERDATA_POINTER{240};
    // Repairs bad centroid calculation of the collision data
    static constexpr ct REPAIR_STATICMESH_COLLISION{241};
    // Added lighting channel support
    static constexpr ct LIGHTING_CHANNEL_SUPPORT{242};
    // LODGroups for particle systems
    static constexpr ct PARTICLESYSTEM_LODGROUP_SUPPORT{243};
    // Changed default volumes for MikeL, propagating to all instances
    static constexpr ct SOUNDNODEWAVE_DEFAULT_CHANGE{244};
    // Added EngineVersion to FPackageFileSummary
    static constexpr ct PACKAGEFILESUMMARY_CHANGE{245};
    // Particles with linear color
    static constexpr ct PARTICLESYSTEM_LINEARCOLOR_SUPPORT{246};
    // Added ExportFlags to FObjectExport
    static constexpr ct FOBJECTEXPORT_EXPORTFLAGS{247};
    // Removed COMPONENT_CLASS_BRIDGE code
    static constexpr ct REMOVED_COMPONENT_CLASS_BRIDGE{248};
    // Moved ExportMap and ImportMap to beginning of file and extended FPackageFileSummary
    static constexpr ct MOVED_EXPORTIMPORTMAPS_ADDED_TOTALHEADERSIZE{249};
    // Introduced concept of default poly flags
    static constexpr ct DEFAULTPOLYFLAGS_CHANGE{250};
    static constexpr ct USTRUCT_SERIALIZETAGGEDPROPERTIES_BROKEN{250};
    // Changed lazy array serialization
    static constexpr ct LAZYARRAY_SERIALIZATION_CHANGE{251};
    // Added USoundNodeMixer::InputVolume
    static constexpr ct USOUNDNODEMIXER_INPUTVOLUME{252};
    // Added version number for precooked physics data
    static constexpr ct SAVE_PRECOOK_PHYS_VERSION{253};
    // Added compression support to TLazyArray
    static constexpr ct LAZYARRAY_COMPRESSION{254};
    // Changed the UI system to use instances of UIState for tracking ui menu states, rather than child classes of UIState
    static constexpr ct CHANGED_UISTATES{255};
    // Fixed brush polyflags defaulting to PF_DefaultFlags which should ONLY be the case for surfaces and polys but not for brushes
    static constexpr ct FIXED_BRUSH_POLYFLAGS{256};
    // Made UIAction.ActionMap transient
    static constexpr ct MADE_ACTIONMAP_TRANSIENT{257};
    // Safe version for UStruct serialization bug
    static constexpr ct USTRUCT_SERIALIZETAGGEDPROPERTIES_FIXED{258};
    // Added terrain InfoFlags
    static constexpr ct TERRAIN_ADDING_INFOFLAGS{259};
    // Added PayloadFilename to FLazyLoader
    static constexpr ct LAZYLOADER_PAYLOADFILENAME{260};
    // Added CursorMap to UISkin
    static constexpr ct ADDED_CURSOR_MAP{261};
    // Static mesh property fixup
    static constexpr ct STATICMESH_PROPERTY_FIXUP{262};
    // InfoData in terrains error... wasn't copy-n-pasting correctly so saved maps are botched
    static constexpr ct TERRAIN_INFODATA_ERROR{263};
    // NavigationPoints were having their DrawScale incorrectly changed by the editor, so saved maps need to have it reset to the default
    static constexpr ct NAVIGATIONPOINT_DRAWSCALE_FIXUP{264};
    // Changed USequenceOp.SeqOpOutputLink.LinkAction from name to object reference
    static constexpr ct CHANGED_LINKACTION_TYPE{265};
    // Replaced TLazyArray with FUntypedBulkData
    static constexpr ct REPLACED_LAZY_ARRAY_WITH_UNTYPED_BULK_DATA{266};
    // Components no longer serialize TemplateName unless the component is a template
    // Fixed ObjectArchetype for components not always pointing to correct object
    static constexpr ct FIXED_COMPONENT_TEMPLATES{267};
    // Static mesh property fixup... again
    static constexpr ct STATICMESH_PROPERTY_FIXUP_2{268};
    // Added folder name to UPackage
    static constexpr ct FOLDER_ADDED{269};
    // Changed WarGame's ActorFactories to be name only and on save store a reference to the content they
    //      need to spawn.  This makes it so we don't have all possible content loaded when only needed a subset
    static constexpr ct WARFARE_FACTORIES_ONLY_REF_WHAT_THEY_NEED{270};
    // Fixed 2D array of floats serialized by FStaticMeshTriangleBulkData::SerializeElement for UVs to match
    //		the memory layout as required by bulk serialization
    static constexpr ct FIXED_TRIANGLE_BULK_DATA_SERIALIZATION{271};
    // Hardcoded FTerrainMaterialMask bit size
    static constexpr ct HARDCODED_TERRAIN_MATERIAL_MASK_SIZE{272};
    // Removed UPrimitiveComponent->ComponentGuid
    static constexpr ct REMOVED_COMPONENT_GUID{273};
    // Refactored UISkin into two classes (UISkin/UICustomSkin)
    static constexpr ct REFACTORED_UISKIN{274};
    // Added level only lighting option, defaults to TRUE for static only lights
    static constexpr ct ADDED_LEVEL_ONLY_LIGHTING_OPTION{275};
    // Added platform flags to UClass
    static constexpr ct ADDED_PLATFORM_FLAGS{276};
    // Added CookedContentVersion to FPackageFileSummary
    static constexpr ct PACKAGEFILESUMMARY_CHANGE_COOK_VER_ADDED{277};
    // Made FLinearColor serialize as a unit
    static constexpr ct CHANGED_FLINEARCOLOR_SERIALIZATION{278};
    // Made FLinearColor serialize as a unit
    static constexpr ct MADE_IMMUTABLE_NONINHERIT{279};
    // Added per level navigation lists for streaming level fixups
    static constexpr ct PERLEVEL_NAVLIST{280};
    // Added SourceStyleID to UIStyle_Combo
    static constexpr ct ADDED_SOURCESTYLEID{281};
    // Integrated FaceFX 1.5 and cleaned up FaceFX serialization
    static constexpr ct FACEFX_1_5_UPGRADE{282};
    // Remapped SoundCueLocalized instances to SoundCue
    static constexpr ct REMAPPED_SOUNDCUELOCALIZED_TO_SOUNDCUE{283};
    // Added USoundNodeConcatenator::InputVolume
    static constexpr ct USOUNDNODECONCATENATOR_INPUTVOLUME{284};
    // Pre-cook physics data for per-triangle static mesh collision.
    static constexpr ct PRECOOK_PERTRI_PHYS_STATICMESH{285};
    // Changed FInputKeyAction to have a array of UIAction instead of a single UIAction.
    static constexpr ct INPUTKEYACTION_HAS_ARRAY_OF_UIACTION{286};
    // Added UInterpTrackSound::PostLoad for setting the volume and pitch of existing Matinee sound keys.
    static constexpr ct INTERP_TRACK_SOUND_VOLUME_PITCH{287};
    // Changed UClass.Interfaces to be a map
    static constexpr ct CHANGED_INTERFACES_TO_MAP{288};
    // Added animation compression.
    static constexpr ct ANIMATION_COMPRESSION{289};
    // Rewrote simplified collision.
    static constexpr ct NEW_SIMPLE_CONVEX_COLLISION{290};
    // Eliminated book-keeping overhead in animation compression.
    static constexpr ct ANIMATION_COMPRESSION_SINGLE_BYTESTREAM{291};
    // Operations on UAnimSequence::CompressedByteStream are now aligned to four bytes.
    static constexpr ct ANIMATION_COMPRESSION_FOUR_BYTE_ALIGNED{292};
    // Added inclusion/ exclusion volumes to light component
    static constexpr ct ADDED_LIGHT_VOLUME_SUPPORT{293};
    // Added permuted data for simplified collision to use SIMD instructions
    static constexpr ct SIMD_SIMPLIFIED_COLLISION_DATA{294};
    // Fix distributions on DistanceCrossFade
    static constexpr ct DISTANCE_CROSSFADE_DISTRIBUTIONS_RESET{295};
    // Added NameIndexMap to USkeletalMesh to speed up MatchRefBone
    static constexpr ct ADD_SKELMESH_NAMEINDEXMAP{296};
    // Rendering refactor
    static constexpr ct RENDERING_REFACTOR{297};
    // Terrain material resource serialization
    static constexpr ct TERRAIN_MATERIALRESOURCE_SERIALIZE{298};
    // Adding ScreenPositionScaleBiasParameter and SceneDepthCalcParameter
    //		parameters to FMaterialPixelShaderParameters
    static constexpr ct SCREENPOSSCALEBIAS_SCENEDEPTHCALC_PARAMETERS{299};
    // Added TwoSidedSignParameter to FMaterialPixelShaderParameters
    static constexpr ct TWOSIDEDSIGN_PARAMETERS{300};
    // A checkpoint to force all materials to be recompiled
    static constexpr ct MATERIAL_RECOMPILE_CHECKPOINT{301};
    // FDistributions
    static constexpr ct FDISTRIBUTIONS{302};
    // Encapsulated UIDockingSet
    static constexpr ct UIDOCKINGSET_CHANGED{303};
    // Implemented FalloffExponent in Gemini
    static constexpr ct FALLOFF_EXPONENT_GEMINI{304};
    // Remapping TextureRenderTarget to TextureRenderTarget2D
    static constexpr ct REMPAP_TEXTURE_RENDER_TARGET{305};
    // Added compilation errors to FMaterial
    static constexpr ct FMATERIAL_COMPILATION_ERRORS{306};
    // Added platform mask to shader cache
    static constexpr ct ADDED_PLATFORMTOSERIALIZEMASK{307};
    // Forcing all FRawSistributions to be rebuilt
    static constexpr ct FDISTRIBUTION_FORCE_DIRTY{308};
    // Enabled single-pass component instancing
    static constexpr ct SINGLEPASS_COMPONENT_INSTANCING{309};
    // Added profiles to AimOffset node
    static constexpr ct AIMOFFSET_PROFILES{310};
    // Added NumInstructions to FShader
    static constexpr ct SHADER_NUMINSTRUCTIONS{311};
    // Rewrote decals for the new renderer.
    static constexpr ct DECAL_REFACTOR{312};
    // Moved lowest LOD regeneration to PostLoad.
    static constexpr ct EMITTER_LOWEST_LOD_REGENERATION{313};
    // Rotated light-map basis to allow seamless mirroring of UVs over texture X axis.
    static constexpr ct LIGHTMAP_SYMMETRIC_OVER_X{314};
    // Remove CollisionModel from StaticMesh
    static constexpr ct REMOVE_STATICMESH_COLLISIONMODEL{315};
    // Code to convert legacy skylight-primitive interaction semantics to light channels.
    static constexpr ct LEGACY_SKYLIGHT_CHANNELS{316};
    // Recompile shaders for depth-bias expression fix.
    static constexpr ct DEPTHBIAS_SHADER_RECOMPILE{317};
    // Recompile shaders for vertex light-map fix.
    static constexpr ct VERTEX_LIGHTMAP_SHADER_RECOMPILE{318};
    // Recompile global shaders for modulated shadows
    static constexpr ct MOD_SHADOW_SHADER_RECOMPILE{319};
    // Recompile emissive shaders for sky light lower hemisphere support.
    static constexpr ct SKYLIGHT_LOWERHEMISPHERE_SHADER_RECOMPILE{320};
    // Serialize TTransArray owner
    static constexpr ct SERIALIZE_TTRANSARRAY_OWNER{321};
    // Rewritten package map that can replicate objects by index without linkers
    static constexpr ct LINKERFREE_PACKAGEMAP{322};
    // Added gamma correction to simple element pixel shader
    static constexpr ct SIMPLEELEMENTSHADER_GAMMACORRECTION{323};
    // Fixed up PreviewLightRadius for PointLightComponents
    static constexpr ct FIXED_POINTLIGHTCOMPONENT_LIGHTRADIUS{324};
    // Added ColorScale and OverlayColor to GammaCorrectionPixelShader
    static constexpr ct GAMMACORRECTION_SHADER_RECOMPILE{325};
    // Added texture dependency length information to FMaterial
    static constexpr ct MATERIAL_TEXTUREDEPENDENCYLENGTH{326};
    // Added cached cooked audio data for Xbox 360
    static constexpr ct ADDED_CACHED_COOKED_XBOX360_DATA{327};
    // Added color saturate when doing a pow to the simple/gamma pixel shaders
    static constexpr ct SATURATE_COLOR_SHADER_RECOMPILE{328};
    // Changed the DeviceZ to WorldZ conversion shader
    static constexpr ct DEVICEZ_CONVERT_SHADER_RECOMPILE{329};
    // Added bIsMasked to UMaterial (affects velocity shaders)
    static constexpr ct MATERIAL_ISMASKED_FLAG{330};
    // AimOffset Nodes used Quaterions intead of Rotators
    static constexpr ct AIMOFFSET_ROT2QUAT{331};
    // Replaced ULightMap* with FLightMap*
    static constexpr ct LIGHTMAP_NON_UOBJECT{332};
    // TResourceArray usage for mesh rendering data
    static constexpr ct USE_UMA_RESOURCE_ARRAY_MESH_DATA{333};
    // Added package compression
    static constexpr ct ADDED_PACKAGE_COMPRESSION_SUPPORT{334};
    // Changed terrain shader to only be compiled for terrain materials
    static constexpr ct SHADER_RECOMPILE_FOR_TERRAIN_MATERIALS{335};
    // Changed the permuted planes in FConvexVolume to include repeats so that pure SIMD tests can be done
    static constexpr ct CONVEX_VOLUMES_PERMUTED_PLANES_CHANGE{336};
    // Removed redudant enums from UIComp_AutoAlign
    static constexpr ct REMOVED_REDUNDANT_ENUMS{337};
    // VelocityShader/MotionBlurShader recompile
    static constexpr ct MOTIONBLURSHADER_RECOMPILE{338};
    // Added color exp bias term to simple elemnt pixel shader
    static constexpr ct SIMPLE_ELEMENT_SHADER_RECOMPILE{339};
    // Added CompositeDynamic lighting channel
    static constexpr ct COMPOSITEDYNAMIC_LIGHTINGCHANNEL{340};
    // Recompile modulated shadow pixel shader
    static constexpr ct MODULATESHADOWPROJECTION_SHADER_RECOMPILE{341};
    // Upgrading to July XDK requires recompiling shaders
    static constexpr ct JULY_XDK_UPGRADE{342};
    // FName change (splits an FName to name and number pair)
    static constexpr ct FNAME_CHANGE_NAME_SPLIT{343};
    // Recompile translucency pixel shader.
    static constexpr ct TRANSLUCENCY_SHADER_RECOMPILE{344};
    // Added code to fix PointLightComponents that have an invalid PreviewLightRadius [presumably] resulting from old T3D text being pasted into levels
    static constexpr ct FIXED_POINTLIGHTCOMPONENT_LIGHTRADIUS_AGAIN{345};
    // VSM Shadow projection. Recompile shadow projection shaders
    static constexpr ct SHADER_VSM_SHADOW_PROJECTION{346};
    // Changed how old name tables are loaded to split the name earlier to reduce extra FNames in memory from old packages
    static constexpr ct NAME_TABLE_LOADING_CHANGE{347};
    // Added code to fix PointLightComponents that have an invalid PreviewLightRadius component (isn't the same component as the one contained in the owning actor's components array)
    static constexpr ct FIXED_PLC_LIGHTRADIUS_POST_COMPONENTFIX{348};
    // Fix for permuting vertex data for FConvexElem and FConvexVolume
    static constexpr ct FIX_CONVEX_VERTEX_PERMUTE{349};
    // Terrain serialize material resource guids
    static constexpr ct TERRAIN_SERIALIZE_MATRES_GUIDS{350};
    // USeqAct_Interp now saves the transformations of actors it affects.
    static constexpr ct ADDED_SEQACT_INTERP_SAVEACTORTRANSFORMS{351};
    // Emissive shader optimizations require recompiling shaders
    static constexpr ct EMISSIVE_OPTIMIZATIONS_SHADER_RECOMPILE{352};
    // Only bloom positive scene color values on PC to mimic XBOX
    static constexpr ct DOFBLOOMGATHER_SHADER_RECOMPILE{353};
    //	354,355
    // Recompile fog shader
    static constexpr ct HEIGHTFOG_SHADER_RECOMPILE{355};
    // Recompile VSM filter depth gather shader
    static constexpr ct VSMFILTERGATHER_SHADER_RECOMPILE{356};
    // Added a bUsesSceneColor flag to UMaterial
    static constexpr ct MATERIAL_USES_SCENECOLOR_FLAG{357};
    // StaticMeshes now have physics cooked data saved in them at defined scales.
    static constexpr ct PRECACHE_STATICMESH_COLLISION{358};
    // Terrain packed weight maps
    static constexpr ct TERRAIN_PACKED_WEIGHT_MAPS{359};
    // Upgrade to August XDK
    static constexpr ct AUGUST_XDK_UPGRADE{360};
    // Force recalculation of the peak active particles
    static constexpr ct RECALC_PEAK_ACTIVE_PARTICLES{361};
    // Added setable max bone influences to GPU skin vertex factory and max influences to skel mesh chunks
    static constexpr ct GPUSKIN_MAX_INFLUENCES_OPTIMIZATION{362};
    // Added an option to control the depth bias when rendering shadow depths
    static constexpr ct SHADOW_DEPTH_SHADER_RECOMPILE{363};
    // Merge all static mesh vertex data into a single vertex buffer
    static constexpr ct STATICMESH_VERTEXBUFFER_MERGE{364};
    // Precomputed 'force stream mips' array in ULevel
    static constexpr ct LEVEL_FORCE_STREAM_TEXTURES{365};
    // Recompile FUberPostProcessBlendPixelShader to fix shadow color clamping
    static constexpr ct UBERPOSTPROCESSBLEND_PS_RECOMPILE{366};
    // VelocityShader recompile
    static constexpr ct VELOCITYSHADER_RECOMPILE{367};
    // Level streaming volume changes
    static constexpr ct ADDED_LEVELSTREAMINGVOLUME_USAGE{368};
    // Changed LOADING_COMPRESSION_CHUNK_SIZE from 32K to 128K
    static constexpr ct CHANGED_COMPRESSION_CHUNK_SIZE_TO_128{369};
    // Terrain vertex factory shader has been changed to use MulMatrix
    static constexpr ct RECOMPILE_TERRAIN_SHADERS{370};
    // RateScale has been added to AnimNodeSynch groups.
    static constexpr ct ANIMNODESYNCH_RATESCALE{371};
    // Serialization of the animation compression bytestream now accounts for padding.
    static constexpr ct ANIMATION_COMPRESSION_PADDING_SERIALIZATION{372};
    // RateScale has been added to AnimNodeSynch groups.
    static constexpr ct DOFBLOOMGATHER_DISTORTION_SHADER_RECOMPILE{373};
    // Added code to fix SpotLightComponents that have an invalid PreviewInnerCone and PreviewOuterCone component (isn't the same component as the one contained in the owning actor's components array)
    static constexpr ct FIXED_SPOTLIGHTCOMPONENTS{374};
    // Added UExporter::PreferredFormatIndex.
    static constexpr ct ADDED_UExPORTER_PREFFERED_FORMAT{375};
    // Added cached cooked audio data for PS3
    static constexpr ct ADDED_CACHED_COOKED_PS3_DATA{376};
    // Added property metadat to UClass
    static constexpr ct ADDED_PROPERTY_METADATA{377};
    // Added property metadat to UClass
    static constexpr ct DECAL_STATIC_DECALS_SERIALIZED{378};
    // Added Hardware PCF support, requires shadow filter shaders recompile
    static constexpr ct HARDWARE_PCF{379};
    // Added cached cooked ogg vorbis data for the PC
    static constexpr ct ADDED_CACHED_COOKED_PC_DATA{380};
    // Changed the filter buffer to be fixed point, which allows filtering on all hardware
    static constexpr ct FIXEDPOINT_FILTERBUFFER{381};
    // Upgrade to XMA2
    static constexpr ct XMA2_UPGRADE{382};
    // Upgrade to XMA2
    static constexpr ct ADDED_RAW_SURROUND_DATA{383};
    // Fixed a problem that was causing curves to have incorrect tangents at end points.
    static constexpr ct FIXED_CURVE_INTERP_TANGENTS{384};
    // Fixed versioning problem for SoundNodeWave
    static constexpr ct UPDATED_SOUND_NODE_WAVE{385};
    // Remove RigidBodyIgnorePawns flag.
    static constexpr ct REMOVE_RB_IGNORE_PAWNS{386};
    // Fixed a bug with CollisionType handling that caused some actors to have collision incorrectly turned off after being edited
    static constexpr ct COLLISIONTYPE_FIX{387};
    // Fix for using wrong values when indexing into the VertexData array and on the duplicated verts at the end
    static constexpr ct FIX_BAD_INDEX_CONVEX_VERTEX_PERMUTE{388};
    // Added lightmap texture coordinates to FDecalVertex.
    static constexpr ct DECAL_ADDED_DECAL_VERTEX_LIGHTMAP_COORD{389};
    // Added NumChannels to SoundNodeWave
    static constexpr ct ADDED_NUM_CHANNELS{390};
    // Changed terrain to be high-res edit
    static constexpr ct TERRAIN_HIRES_EDIT{391};
    // Reversed order of gamma correction and rescaling of vertex light-maps to match texture light-maps.
    static constexpr ct VERTEX_LIGHTMAP_GAMMACORRECTION_FIX{392};
    // Reversed order of gamma correction and rescaling of vertex light-maps to match texture light-maps.
    static constexpr ct ADDED_LOOP_INDEFINITELY{393};
    // Added texture density material shaders
    static constexpr ct TEXTUREDENSITY{394};
    // Added fallbacks for lack of floating point blending support.
    static constexpr ct FP_BLENDING_FALLBACK{395};
    // Added CollisionType to ActorFactoryDynamicSM and deprecated collision flags in that class and subclasses
    static constexpr ct ADD_COLLISIONTYPE_TO_ACTORFACTORYDYNAMICSM{396};
    // Forcing all FRawSistributions to be rebuilt (fixes very short in time curves, and optimizes 2 keyframe linear 'curves')
    static constexpr ct FDISTRIBUTION_FORCE_DIRTY2{397};
    // Added support for decals on GPU-skinned skeletal meshes.
    static constexpr ct DECAL_SKELETAL_MESHES{398};
    // Added SP_PCD3D_SM2 shader platform
    static constexpr ct SM2_PLATFORM{399};
    // Added support for decals on CPU-skinned skeletal meshes.
    static constexpr ct DECAL_CPU_SKELETAL_MESHES{400};
    // Temporarily disabled support for unlit skinned decal materials for want of shader constants.
    static constexpr ct DECAL_DISABLED_UNLIT_MATERIALS_SKELETAL_MESHES{401};
    // Removed registers from skiined decal vertex factory; reenabled unlit skinned decal materials.
    static constexpr ct DECAL_REMOVED_VELOCITY_REGISTERS{402};
    // Added Fetch4 shadow shaders which are automatically used on supporting ATI cards.
    static constexpr ct IMPLEMENTED_FETCH4{403};
    // Moved GPU skinned decal and non-decal vertex factory shader code into the same file.
    static constexpr ct DECAL_MERGED_W_GPUSKIN_SHADER_CODE{404};
    // TEXCOORD6,TEXCOORD7 used instead of POSITION1,NORMAL1 since those semantics are not supported by Cg.
    static constexpr ct REMOVED_POS1_NORM1_SHADER_CODE{405};
    // Added support for static parameters
    static constexpr ct STATIC_MATERIAL_PARAMETERS{406};
    // PS3 shader recompile for         pow()
    static constexpr ct PS3SHADER_RECOMPILE{407};
    // Shader recompile for Full/Partial Motion Blur
    static constexpr ct FULLMOTIONBLUR_RECOMPILE{408};
    // Added support for being able to rename material instance parameters.
    static constexpr ct IMPLEMENTED_MIC_PARAM_RENAMING{409};
    // Added material fallbacks
    static constexpr ct MATERIAL_FALLBACKS{410};
    // Added support for terrain morphing between tessellation levels.
    static constexpr ct TERRAIN_MORPHING_OPTION{411};
    // PS3 now stores depth in the alpha channel.
    static constexpr ct PS3SHADER_RECOMPILE_ALPHADEPTH{412};
    // Optimized motionblur shader
    static constexpr ct MOTIONBLUROPTIMZED{413};
    // Have to force terrain shaders to recompile for PC...
    static constexpr ct TERRAIN_MORPHING_OPTION_RECOMPILE{414};
    // Added DependsMap to ULinkerLoad
    static constexpr ct ADDED_LINKER_DEPENDENCIES{415};
    // Auto-add keys for the lookup track for a movement track in matinee.
    static constexpr ct MATINEE_MOVEMENT_LOOKUP_TRACK_IMPLEMENTED{416};
    // Added lighting channel support to BSP surfaces.
    static constexpr ct BSP_LIGHTING_CHANNEL_SUPPORT{417};
    // Added shader change detection and other debug functions
    static constexpr ct SHADER_CRC_CHECKING{418};
    // Changed emissive vertex light-map shader to swizzle VET_Color inputs on PS3 to make it compatible with FColor.
    static constexpr ct LIGHTMAP_PS3_BYTEORDER_FIX{419};
    // Changed emissive vertex light-map shader to swizzle VET_Color inputs on PS3 to make it compatible with FColor.
    static constexpr ct CLEANUP_SOUNDNODEWAVE{420};
    // Added a shared shader parameter for rendertarget color bias factor
    static constexpr ct SHADER_RENDERTARGETBIAS{421};
    // Added tracking information about what components were dropped in order to get a fallback material to compile.
    static constexpr ct FALLBACK_DROPPED_COMPONENTS_TRACKING{422};
    // Fixed a bug where Actors with bBlockActors and !CollisionComponent->bBlockActors would get set to COLLIDE_Touch instead of COLLIDE_CustomDefault,
    //		potentially causing the Actor's bBlockActors to be set to false incorrectly
    static constexpr ct FIXED_INCORRECT_COLLISIONTYPE{423};
    // Fixed UIScrollbars but they all need to be recreated
    static constexpr ct FIXED_UISCROLLBARS{424};
    // Fixed UIScrollbars but they all need to be recreated
    static constexpr ct DEPRECATED_FONIX_417{425};
    // Handle missing vertex factories during serialization
    static constexpr ct HANDLE_NOT_EXISTING_VERTEX_FACTORIES{426};
    // Implemented fog volumes for all platforms
    static constexpr ct FOGVOLUMES_ALLPLATFORMS{427};
    // Serialize enums by name	(bad change)
    static constexpr ct ENUM_VALUE_SERIALIZED_BY_NAME{428};
    // Removed redundant UI behavior flag
    static constexpr ct REMOVED_DISALLOW_REPARENTING_FLAG{429};
    // Added UWorld::ExtraReferencedObjects
    static constexpr ct ADDED_WORLD_EXTRA_REFERENCED_OBJECTS{430};
    // Added support for translucency in fog volumes
    static constexpr ct TRANSLUCENCY_IN_FOG_VOLUMES{431};
    // Changed the class of the Increment/Decrement buttons in UIScrollbar; need to be recreated
    static constexpr ct FIXED_UISCROLLBAR_BUTTONS{432};
    // Updated foliage vertex factory shader
    static constexpr ct FOLIAGE_VERTEX_FACTORY_INSTANCING_SHADER{433};
    // Added support for static mesh vertex colors
    static constexpr ct STATICMESH_VERTEXCOLOR{434};
    // Add support for per-poly collision checks against specified rigid sections of skel meshes
    static constexpr ct SKELMESH_BONE_KDOP{435};
    // Shared vertex shader parameters
    static constexpr ct SHARED_SHADER_PARAMS{436};
    // April 2007 XDK upgrade requires tossing cooked audio data
    static constexpr ct APRIL_2007_XDK_UPGRADE{437};
    // Recompile the uberpostprocess blend pixel shader
    static constexpr ct UBERPOSTPROCESSBLEND_PS_RECOMPILE_2{438};
    // Added support for translucency lit by light-map
    static constexpr ct TRANSLUCENCY_LIT_BY_LIGHTMAP{439};
    // Added support for lit decals on terrain.
    static constexpr ct ADDED_LIT_TERRAIN_DECALS{440};
    // Merge sprite and subUV particles into a single shader
    static constexpr ct PARTICLE_SPRITE_SUBUV_MERGE{441};
    // Added SpeedTree static lighting support
    static constexpr ct SPEEDTREE_STATICLIGHTING{442};
    // Rescale and compress particle thumbnails
    static constexpr ct RESCALE_AND_COMPRESS_PARTICLE_THUMBNAILS{443};
    // Changed UIRoot.DockingSet.DockPadding to a UIScreenValue
    static constexpr ct CHANGED_DOCKPADDING_VARTYPE{444};
    // Added shaders and lightmaps for simple lighting.
    static constexpr ct ADDED_SIMPLE_LIGHTING{445};
    // Recompile GPU skin morph blending vertex factories
    static constexpr ct GPU_SKIN_MORPH_VF_RECOMPILE{446};
    // Move particle materials to RequiredModule (to allow LODing)
    static constexpr ct PARTICLE_MATERIALS_TO_REQUIRED_MODULE{447};
    // Integrated SpeedTree vertex shader rendering
    static constexpr ct SPEEDTREE_VERTEXSHADER_RENDERING{448};
    // Changed enum serialization to be by name
    static constexpr ct ENUM_VALUE_SERIALIZED_BY_NAMEV2{449}; // I added v2 as the name were exact same, krowe moh
    // Force distributions to be rebuilt.
    static constexpr ct FDISTRIBUTION_FORCE_DIRTY3{450};
    // Recompile DistortionApply and DepthOnly shaders to apply optimizations.
    static constexpr ct DISTORTION_AND_DEPTHONLY_RECOMPILE{451};
    // Terrain-related vertex factories now control lightmap specular via ModifyCompilationEnvironment.
    static constexpr ct TERRAIN_VERTEX_FACTORIES_LIGHTMAP_SPECULAR{452};
    // Sanity checking information for BulkSerialize
    static constexpr ct ADDED_BULKSERIALIZE_SANITY_CHECKING{453};
    // Removed zone mask
    static constexpr ct REMOVED_ZONEMASK{454};
    // Recompile PS3 shaders for trimming and optimizations.
    static constexpr ct PS3_SHADER_RECOMPILE{455};
    // Resave material compile errors to remove expression references.
    static constexpr ct MATERIAL_ERROR_RESAVE{456};
    // Changed all UIScreenValue members into UIScreenValue_Extent members
    static constexpr ct CHANGED_SCREENVALUE_VARTYPE{457};
    // Fixed morphing terrain on PS3
    static constexpr ct PS3_MORPH_TERRAIN{458};
    // Upgraded to the April 07 DirectX SDK
    static constexpr ct APRIL07_DXSDK_UPGRADE{459};
    // Downgraded to Oct 06 DirectX SDK
    static constexpr ct OCT06_DXSDK_DOWNGRADE{460};
    // Changed native serialization in UIDynamicDataProvidder
    static constexpr ct ADDED_COLLECTION_DATA{461};
    // Fog Volumes affect particles again
    static constexpr ct REENABLED_PARTICLE_FOGGING{462};
    // Remove cooked terrain data (using heightfield now)
    static constexpr ct REMOVE_COOKED_PHYS_TERRAIN{463};
    // Added ComponentElementIndex to FBSPNode
    static constexpr ct ADDED_COMPONENT_ELEMENT_INDEX{464};
    // Terrain decal tangents now correctly oriented.
    static constexpr ct TERRAIN_DECAL_TANGENTS{465};
    // Separated static mesh positions into a separate buffer
    static constexpr ct SEPARATED_STATIC_MESH_POSITIONS{466};
    // Removed PrimitiveComponent's transient WorldToLocal Matrix to save memory since the FPrimitiveSceneInfo's cached copy is what will be used most
    static constexpr ct REMOVED_PRIMITIVE_COMPONENT_WORLD_TO_LOCAL{467};
    // Changed k-dop indices back to WORD
    static constexpr ct KDOP_DWORD_TO_WORD{468};
    // Added material position transform
    static constexpr ct MATERIAL_POSITION_TRANSFORM{469};
    // Add new BVTree structure for terrain collision
    static constexpr ct ADD_TERRAIN_BVTREE{470};
    // Terrain patch bounds get generated 'on-demand'
    static constexpr ct TERRAIN_PATCHBOUNDS_ONDEMAND{471};
    // ===
    static constexpr ct MovedColorFromUVItem{472};
    static constexpr ct AddedCastShadow{473};
    static constexpr ct AddedFullPrecisionUV{474};
    static constexpr ct AddedPackageFlags{475};
    static constexpr ct AddedRemovedNormal{477};
    static constexpr ct AddedPackageSource{482};
    // === versions missing (LMK if you find it)
    // Min version for content resave
    static constexpr ct CONTENT_RESAVE_AUGUST_2007_QA_BUILD{491};
    // Static mesh version bump, package version bumped to ease resaving
    static constexpr ct STATICMESH_VERSION_16{492};
    // Used 16 bit float UVs for skeletal meshes
    static constexpr ct USE_FLOAT16_SKELETAL_MESH_UVS{493};
    // Store two tangent basis vectors instead of three to save memory (skeletal mesh vertex buffers)
    static constexpr ct SKELETAL_MESH_REMOVE_BINORMAL_TANGENT_VECTOR{494};
    // Terrain collision data stored in world space.
    static constexpr ct TERRAIN_COLLISION_WORLD_SPACE{495};
    // Removed DecalManager ref from UWorld
    static constexpr ct REMOVED_DECAL_MANAGER_FROM_UWORLD{496};
    // Modified SpeedTree vertex factory shader parameters.
    static constexpr ct SPEEDTREE_SHADER_CHANGE{497};
    // Fix height-fog pixel shader 4-layer
    static constexpr ct HEIGHTFOG_PIXELSHADER_START_DIST_FIX{498};
    // MotionBlurShader recompile (added clamping to render target extents)
    static constexpr ct MOTIONBLURSHADER_RECOMPILE_VER2{499};
    // Separate pass for LDR BLEND_Modulate transparency mode
    // Modulate preserves dest alpha (depth)
    static constexpr ct SM2_BLENDING_SHADER_FIXES{500};
    // Terrain material fallback support
    static constexpr ct ADDED_TERRAIN_MATERIAL_FALLBACK{501};
    // Modified shaders to support D3D10, and upgraded to August DirectX SDK
    static constexpr ct D3D10_SHADER_PARAMETER_CHANGES{502};
    // Added support for multi-column collections to UIDynamicFieldProvider
    static constexpr ct ADDED_MULTICOLUMN_SUPPORT{503};
    // Serialize cached displacement values for terrain
    static constexpr ct TERRAIN_SERIALIZE_DISPLACEMENTS{504};
    // Fixed bug which allowed multiple instances of a UIState class get added to style data maps
    static constexpr ct REMOVED_PREFAB_STYLE_DATA{505};
    // Exposed separate horizontal and vertical texture scale for material texture lookups
    //  Various font changes that affected serialization
    static constexpr ct FONT_FORMAT_AND_UV_TILING_CHANGES{506};
    // Changed UTVehicleFactory to use a string for class reference in its defaults
    static constexpr ct UTVEHICLEFACTORY_USE_STRING_CLASS{507};
    // Fixed the special 0.0f value in the velocity buffer that is used to select between background velocity or dynamic velocity
    static constexpr ct BACKGROUNDVELOCITYVALUE{508};
    // Reset vehicle usage flags on some NavigationPoints that had been incorrectly set
    static constexpr ct FIXED_NAV_VEHICLE_USAGE_FLAGS{509};
    // Changed Texture2DComposite to inherit from Texture instead of Texture2D.
    static constexpr ct TEXTURE2DCOMPOSITE_BASE_CHANGE{510};
    // Fixed fonts serializing all members twice.
    static constexpr ct FIXED_FONTS_SERIALIZATION{511};
    // Bump to break full version content to work with demo
    static constexpr ct FULL_VERSION_OF_UT3_BUMP{512};
    // Throw away Atrac3 data, create MP3 data
    static constexpr ct UPGRADE_TO_MP3{513};
    // -
    static constexpr ct STATICMESH_FRAGMENTINDEX{514};
    // Added Draw SkelTree Manager. Added FColor to FMeshBone serialization.
    static constexpr ct SKELMESH_DRAWSKELTREEMANAGER{515};
    // Added AdditionalPackagesToCook to FPackageFileSummary
    static constexpr ct ADDITIONAL_COOK_PACKAGE_SUMMARY{516};
    // Add neighbor info to FFragmentInfo
    static constexpr ct FRAGMENT_NEIGHBOUR_INFO{517};
    // Added interior fragment index
    static constexpr ct FRAGMENT_INTERIOR_INDEX{518};
    // Added bCanBeDestroyed and bRootFragment
    static constexpr ct FRAGMENT_DESTROY_FLAGS{519};
    // Add exterior surface normal and neighbor area info to FFragmentInfo
    static constexpr ct FRAGMENT_EXT_NORMAL_NEIGH_DIM{520};
    // Add core mesh 3d offset and scale
    static constexpr ct FRACTURE_CORE_SCALE_OFFSET{521};
    // Updated mp3 format to account for multichannel sounds
    static constexpr ct MP3_FORMAT_UPDATE{522};
    // Moved particle SpawnRate and Burst info into their own module.
    static constexpr ct PARTICLE_SPAWN_AND_BURST_MOVE{523};
    // Share modules across particle LOD levels where possible.
    static constexpr ct PARTICLE_LOD_MODULE_SHARE{524};
    // Fixing up TypeData modules not getting pushed into lower LODs
    static constexpr ct PARTICLE_LOD_MODULE_TYPEDATA_FIXUP{525};
    // Save off PlaneBias with FSM
    static constexpr ct FRACTURE_SAVE_PLANEBIAS{526};
    // Fixing up LOD distributions... (incorrect archetypes caused during Spawn conversion)
    static constexpr ct PARTICLE_LOD_DIST_FIXUP{527};
    // Added DiffusePower to material inputs
    static constexpr ct DIFFUSEPOWER{528};
    // Changed default DiffusePower value
    static constexpr ct DIFFUSEPOWER_DEFAULT{529};
    // Allow for '0' in the particle burst list CountLow slot...
    static constexpr ct PARTICLE_BURST_LIST_ZERO{530};
    // Added AttenAllowedParameter to FModShadowMeshPixelShader
    static constexpr ct MODSHADOWMESHPIXELSHADER_ATTENALLOWED{531};
    // Support for mesh simplification tool.  Static mesh version bump (added named reference to high res source mesh.)
    static constexpr ct STATICMESH_VERSION_18{532};
    // Added automatic fog volume components to simplify workflow
    static constexpr ct AUTOMATIC_FOGVOLUME_COMPONENT{533};
    // Added an optional array of skeletal mesh weights/bones for instancing
    static constexpr ct ADDED_EXTRA_SKELMESH_VERTEX_INFLUENCES{534};
    // Added an optional array of skeletal mesh weights/bones for instancing
    static constexpr ct UNIFORM_DISTRIBUTION_BAKING_UPDATE{535};
    // Replaced classes for sequences associated with PrefabInstances
    static constexpr ct FIXED_PREFAB_SEQUENCES{536};
    // Changed FInputKeyAction's list of sequence actions to a list of sequence output links
    static constexpr ct MADE_INPUTKEYACTION_OUTPUT_LINKS{537};
    // Moved global shaders from UShaderCache to a single global shader cache file.
    static constexpr ct GLOBAL_SHADER_FILE{538};
    // Using MSEnc to encode mp3s rather than MP3Enc
    static constexpr ct MP3ENC_TO_MSENC{539};
    // Fixing up LODValidity...
    static constexpr ct EMITTER_LODVALIDITY_FIX{540};
    // Added optional external specification of static vertex normals.
    static constexpr ct STATICMESH_EXTERNAL_VERTEX_NORMALS{541};
    // Removed 2x2 normal transform for decal materials
    static constexpr ct DECAL_MATERIAL_IDENDITY_NORMAL_XFORM{542};
    // Removed FObjectExport::ComponentMap
    static constexpr ct REMOVED_COMPONENT_MAP{543};
    // Fixed back uniform distributions with lock flags set to something other than NONE
    static constexpr ct LOCKED_UNIFORM_DISTRIBUTION_BAKING{544};
    // Fixed Kismet sequences with illegal names
    static constexpr ct FIXED_KISMET_SEQUENCE_NAMES{545};
    // Added fluid lightmap support
    static constexpr ct ADDED_FLUID_LIGHTMAPS{546};
    // Fixing up LODValidity and spawn module outers...
    static constexpr ct EMITTER_LODVALIDITY_FIX2{547};
    // Fixing incorrect default properties for new foliage parameters
    static constexpr ct FIX_DEFAULT_FOLIAGE_PARAMETERS{548};
    // Add FSM core rotation and 'no physics' flag on chunks
    static constexpr ct FRACTURE_CORE_ROTATION_PERCHUNKPHYS{549};
    // New curve auto-tangent calculations; Clamped auto tangent support
    static constexpr ct NEW_CURVE_AUTO_TANGENTS{550};
    // Removed 2x2 normal transform from decal vertices
    static constexpr ct DECAL_REMOVED_2X2_NORMAL_TRANSFORM{551};
    // Updated decal vertex factories
    static constexpr ct DECAL_VERTEX_FACTORY_VER1{552};
    // Updated fluid vertex factories
    static constexpr ct FLUID_VERTEX_FACTORY{553};
    // Updated decal vertex factories
    static constexpr ct DECAL_VERTEX_FACTORY_VER2{554};
    // Updated the fluid detail normalmap
    static constexpr ct FLUID_DETAIL_UPDATE{555};
    // Fixup particle systems with incorrect distance arrays...
    static constexpr ct PARTICLE_LOD_DISTANCE_FIXUP{556};
    // Added FSM build version
    static constexpr ct FRACTURE_NONCRITICAL_BUILD_VERSION{557};
    // Added DynamicParameter support for particles
    static constexpr ct DYNAMICPARAMETERS_ADDED{558};
    // Added travelspeed parameter to the fluid detail normalmap
    static constexpr ct FLUID_DETAIL_UPDATE2{559};
    // /** replaced bAcceptsDecals,bAcceptsDecalsDuringGameplay with bAcceptsStaticDecals,bAcceptsDynamicDecals */
    static constexpr ct UPDATED_DECAL_USAGE_FLAGS{560};
    // Made bOverrideNormal override the full tangent basis.
    static constexpr ct OVERRIDETANGENTBASIS{563};
    // Made LightComponent bounced lighting settings multiplicative with direct lighting.
    static constexpr ct BOUNCEDLIGHTING_DIRECTMODULATION{564};
    // Added a shader parameter to the FDistortionApplyScreenPixelShader
    static constexpr ct DISTORTIONAPPLYPIXELSHADER_UPDATE{565};
    // Reduced FStateFrame::LatentAction to WORD
    static constexpr ct REDUCED_STATEFRAME_LATENTACTION_SIZE{566};
    // Added GUIDs for updating texture file cache
    static constexpr ct ADDED_TEXTURE_FILECACHE_GUIDS{567};
    // Fixed scene color and scene depth usage
    static constexpr ct FIXED_SCENECOLOR_USAGE{568};
    // Renamed UPrimitiveComponent::CullDistance to MaxDrawDistance
    static constexpr ct RENAMED_CULLDISTANCE{569};
    // Fixing up InterpolationMethod mismatches in emitter LOD levels...
    static constexpr ct EMITTER_INTERPOLATIONMETHOD_FIXUP{570};
    // Fixing up LensFlare ScreenPercentageMaps
    static constexpr ct LENSFLARE_SCREENPERCENTAGEMAP_FIXUP{571};
    // Updated decal vertex factories
    static constexpr ct DECAL_VERTEX_FACTORY_VER3{572};
    // Reimplemented particle LOD check distance time
    static constexpr ct PARTICLE_LOD_CHECK_DISTANCE_TIME_FIX{573};
    // Decal physical material entry fixups
    static constexpr ct DECAL_PHYS_MATERIAL_ENTRY_FIXUP{574};
    // Added persisitent FaceFXAnimSet to the world...
    static constexpr ct WORLD_PERSISTENT_FACEFXANIMSET{575};
    // depcreated redundant editor window position
    // Delete var - SkelControlBase: ControlPosX, ControlPosY, MaterialExpression: EditorX, EditorY
    static constexpr ct DEPRECATED_EDITOR_POSITION{576};
    // moved RawAnimData serialization to native
    static constexpr ct NATIVE_RAWANIMDATA_SERIALIZATION{577};
    // deprecated sound attenuation ranges
    static constexpr ct DEPRECATE_SOUND_RANGES{578};
    // ambient sound update
    static constexpr ct AMBIENT_SOUND_UPDATE{579};
    // new conversion required for multichannel sounds
    static constexpr ct XAUDIO2_MULTICHANNEL_UPDATE{580};
    // new format stored in the XMA2 file to avoid runtime calcs
    static constexpr ct XAUDIO2_FORMAT_UPDATE{581};
    // flip the normal for meshes with negative non-uniform scaling
    static constexpr ct VERTEX_FACTORY_LOCALTOWORLD_FLIP{582};
    // add additional sort flags to sprite/subuv particle emitters
    static constexpr ct NEW_PARTICLE_SORT_MODES{583};
    // added asset thumbnails to packages
    static constexpr ct ASSET_THUMBNAILS_IN_PACKAGES{584};
    // Added Pylon list to Ulevel
    static constexpr ct PYLONLIST_IN_ULEVEL{585};
    // Added local object version number to ULevel and NavMesh
    static constexpr ct NAVMESH_COVERREF{586};
    // Updates and replaces several kismet objects
    static constexpr ct CONVERT_KISMET_OBJECTS{587};
    // poly height var added to polygons in navmesh
    static constexpr ct NAVMESH_POLYHEIGHT{588};
    // simple element shader recompile
    static constexpr ct SIMPLE_ELEMENT_SHADER_VER0{589};
    // added rectangular thumbnail support
    static constexpr ct RECTANGULAR_THUMBNAILS_IN_PACKAGES{590};
    // changed default for SkeletalMeshActor.bCollideActors to FALSE
    static constexpr ct REMOVED_DEFAULT_SKELETALMESHACTOR_COLLISION{591};
    // added skeletalmesh position compression saving 8 bytes
    static constexpr ct SKELETAL_MESH_SUPPORT_PACKED_POSITION{592};
    // removed content tags from objects (obsolete by new asset database system)
    static constexpr ct REMOVED_LEGACY_CONTENT_TAGS{593};
    // added back refs for SplineActors
    static constexpr ct ADDED_SPLINEACTOR_BACK_REFS{594};
    // Changed the format of the base pose for additive animations.
    static constexpr ct NEW_BASE_POSE_ADDITIVE_ANIM_FORMAT{595};
    // Fix up 'Bake and Prune' animations where their num frames doesn't match NumKeys.
    static constexpr ct FIX_BAKEANDPRUNE_NUMFRAMES{596};
    // added full names to package thumbnails
    static constexpr ct CONTENT_BROWSER_FULL_NAMES{597};
    // added profiling system to AnimTree previewing
    static constexpr ct ANIMTREE_PREVIEW_PROFILES{598};
    // added triangle sorting options to skeletal meshes
    static constexpr ct SKELETAL_MESH_SORTING_OPTIONS{599};
    // Lightmass serialization changes
    static constexpr ct INTEGRATED_LIGHTMASS{600};
    // added BoneAtom quaternion math support and convert vars from Matrix
    static constexpr ct FBONEATOM_QUATERNION_TRANSFORM_SUPPORT{601};
    // deprecate distributions from sound nodes
    static constexpr ct DEPRECATE_SOUND_DISTRIBUTIONS{602};
    // added DontSortCategories option to classes
    static constexpr ct DONTSORTCATEGORIES_ADDED{603};
    // Reintroduced lossless compression of Raw Data, and removed redundant KeyTimes array.
    static constexpr ct RAW_ANIMDATA_REDUX{604};
    // Fixed bad additive animation base pose data
    static constexpr ct FIXED_BAD_ADDITIVE_DATA{605};
    // Add per-poly procbuilding ruleset pointer
    static constexpr ct ADD_FPOLY_PBRULESET_POINTER{606};
    // Added precomputed lighting volume to each level
    static constexpr ct GI_CHARACTER_LIGHTING{607};
    // SkeletalMesh Compose now done in 3 passes as opposed to 2.
    static constexpr ct THREE_PASS_SKELMESH_COMPOSE{608};
    // Added bone influence mapping data per bone break
    static constexpr ct ADDED_EXTRA_SKELMESH_VERTEX_INFLUENCE_MAPPING{609};
    // Fix bad AnimSequences.
    static constexpr ct REMOVE_BAD_ANIMSEQ{610};
    // added dual quaternion for skeletalmesh skinning
    static constexpr ct SKELETAL_MESH_DUAL_QUATERNION_SKINNING{611};
    // disabled dual quaternion and need to bump this again for shader
    static constexpr ct SKELETAL_MESH_DISABLE_DQ_SKINNING{612};
    // added editor data to sound classes
    static constexpr ct SOUND_CLASS_SERIALISATION_UPDATE{613};
    // older maps may have improper ProcBuilding textures
    static constexpr ct NEED_TO_CLEANUP_OLD_BUILDING_TEXTURES{614};
    // Mesh paint system
    static constexpr ct MESH_PAINT_SYSTEM{615};
    static constexpr ct MESH_PAINT_SYSTEM_ENUM{MESH_PAINT_SYSTEM.discriminant()};
    // Added ULightMapTexture2D::bSimpleLightmap
    static constexpr ct LIGHTMAPTEXTURE_VARIABLE{616};
    // Normal shadows on the dominant light
    static constexpr ct DOMINANTLIGHT_NORMALSHADOWS{617};
    // Added PlatformMeshData to mesh elements (for PS3 Edge Geometry support)
    static constexpr ct ADDED_PLATFORMMESHDATA{618};
    // changed makeup of FPolyReference
    static constexpr ct FPOLYREF_CHANGE{620};
    // Added bsp element index to the serialized static receiver data for decals
    static constexpr ct DECAL_SERIALIZE_BSP_ELEMENT{621};
    // Added support for automatic, safe cross-level references
    static constexpr ct ADDED_CROSSLEVEL_REFERENCES{623};
    // Changed lightmap encoding to only use two DXT1 textures for directional lightmaps
    static constexpr ct MAXCOMPONENT_LIGHTMAP_ENCODING{624};
    // Added instanced rendering to localvertexfactory
    static constexpr ct XBOXINSTANCING{625};
    // Fixing up emitter editor color issue.
    static constexpr ct FIXING_PARTICLE_EMITTEREDITORCOLOR{626};
    // Added OriginalSizeX/Y to Texture2D
    static constexpr ct ADDED_TEXTURE_ORIGINAL_SIZE{627};
    // Added options to generate particle normals from simple shapes
    static constexpr ct ANALYTICAL_PARTICLE_NORMALS{628};
    // Fixup references to removed deprecated ParticleEmitter.SpawnRate
    static constexpr ct REMOVED_EMITTER_SPAWNRATE{630};
    // Add support for static normal parameters
    static constexpr ct ADD_NORMAL_PARAMETERS{631};
    // Changed UParticleSystem::bLit to be per-LOD
    static constexpr ct PARTICLE_LIT_PERLOD{632};
    // Changed byte property serialization to include the enum the property uses (if any)
    static constexpr ct BYTEPROP_SERIALIZE_ENUM{633};
    // Added InternalFormatLODBias
    static constexpr ct ADDED_TEXTURE_INTERNALFORMATLODBIAS{634};
    // Added an explicit emissive light radius
    static constexpr ct ADDDED_EXPLICIT_EMISSIVE_LIGHT_RADIUS{636};
    // Enabled Custom Thumbnails for shared thumbnail asset types
    static constexpr ct ENABLED_CUSTOM_THUMBNAILS_FOR_SHARED_TYPES{637};
    // Added AnimMetaData system to AnimSequence, auto conversion of BoneControlModifiers to that new system.
    // Fixed FQuatError, automatic animation recompression when needed.
    static constexpr ct ADDED_ANIM_METADATA_FIXED_QUATERROR{638};
    // Changed UStruct serialization to include both on-disk and in-memory bytecode size
    static constexpr ct USTRUCT_SERIALIZE_ONDISK_SCRIPTSIZE{639};
    // Added new ShadowmapCoordinateScaleBias shader parameter for mesh instancing
    static constexpr ct INSTANCED_MESH_SHADOWMAPS{640};
    // Changed the default distance model for the SoundNodeAttenuation class from ATTENUATION_Logarithmic to ATTENUATION_Linear.
    static constexpr ct SOUNDNODEATTENUATION_DISTANCEMODEL_CHANGE{641};
    // Added support for spline mesh offsetting
    static constexpr ct ADDED_SPLINE_MESH_OFFSET{642};
    // Speedtree 5.0 integration
    static constexpr ct SPEEDTREE_5_INTEGRATION{643};
    // Added selected object coloring to Lightmap Density rendering mode
    static constexpr ct LIGHTMAP_DENSITY_SELECTED_OBJECT{644};
    // Added LightmapUVs expression
    static constexpr ct MATEXP_LIGHTMAPUVS_ADDED{645};
    // Switched AnimMetadata_SkelControl to using a list.
    static constexpr ct SKELCONTROL_ANIMMETADATA_LIST{646};
    // Added material vertex shader parameters
    static constexpr ct MATERIAL_EDITOR_VERTEX_SHADER{647};
    // Fixed hit proxy material parameters not getting serialized
    static constexpr ct FIXED_HIT_PROXY_VERTEX_OFFSET{650};
    // Added general OcclusionPercentage material expression
    static constexpr ct ADDDED_OCCLUSION_PERCENTAGE_EXPRESSION{651};
    // Added the ability to shadow indirect only in Lightmass
    static constexpr ct SHADOW_INDIRECT_ONLY_OPTION{652};
    // Changed mesh emitter camera facing options...
    static constexpr ct MESH_EMITTER_CAMERA_FACING_OPTIONS{653};
    // Replaced bSimpleLightmap with LightmapFlags in ULightMapTexture2D
    static constexpr ct LIGHTMAPFLAGS{654};
    // Added the ability for script to bind DLL functions
    static constexpr ct SCRIPT_BIND_DLL_FUNCTIONS{655};
    // Moved uniform expressions from being stored in the UMaterial package to the shader cache
    static constexpr ct UNIFORM_EXPRESSIONS_IN_SHADER_CACHE{656};
    // Added dynamic parameter support and second uv set to beams and trails
    static constexpr ct BEAM_TRAIL_DYNAMIC_PARAMETER{657};
    // Allow random overrides per-section in ProcBuilding meshes
    static constexpr ct PROCBUILDING_MATERIAL_OPTIONS{659};
    // Changed uniform expressions to reference textures by index instead of name
    static constexpr ct UNIFORMEXPRESSION_TEXTUREINDEX{660};
    // Regenerate texture array for old materials, so they match the shadercache.
    static constexpr ct UNIFORMEXPRESSION_POSTLOADFIXUP{661};
    // Separated DOF and Bloom, invalidate shadercache.
    static constexpr ct SEPARATE_DOF_BLOOM{662};
    // Change AnimNotify_Trails to use SamplesPerSecond
    static constexpr ct ANIMNOTIFY_TRAIL_SAMPLEFRAMERATE{664};
    // Support for attaching static decals to instanced static meshes
    static constexpr ct STATIC_DECAL_INSTANCE_INDEX{665};
    // Added support for precomputed shadowmaps to lit decals
    // Teh Forbidden= ?,
    static constexpr ct DECAL_SHADOWMAPS{666};
    // Fixed malformed raw anim data
    static constexpr ct FIXED_MALFORMED_RAW_ANIM_DATA{667};
    // Removed unused velocity values from AnimNotify_Trail sampled data
    static constexpr ct ANIMNOTIFY_TRAILS_REMOVED_VELOCITY{668};
    // Added SpawnRate support to Ribbon emitters
    static constexpr ct RIBBON_EMITTERS_SPAWNRATE{669};
    // Remove ruleset from FPoly and add 'variation name' instead
    static constexpr ct FPOLY_RULESET_VARIATIONNAME{670};
    // Added PreViewTranslationParameter in FParticleInstancedMeshVertexFactoryShaderParameters
    static constexpr ct ADDED_PRE_VIEW_TRANSLATION_PARAMETER{671};
    // Added shader compression functionality
    static constexpr ct SHADER_COMPRESSION{672};
    // Optimized FPropertyTag to store bool properties with 1 byte on disk instead of 4
    static constexpr ct PROPERTYTAG_BOOL_OPTIMIZATION{673};
    // Added iPhone cached data (PVRTC textures)
    static constexpr ct ADDED_CACHED_IPHONE_DATA{674};
    // Added DOFParameters to BasePassVertexShader for translucency DoF
    static constexpr ct ADDED_BASE_PASS_VS_DOF_PARAMETERS{675};
    // Added TextureUsageInfos to UPersistentCookerData for stats tracking
    static constexpr ct ADDED_TEXTURE_USAGE_INFO{676};
    // Fixup for ForceFeedbackSerialization
    static constexpr ct FORCEFEEDBACKWAVERFORM_NOEXPORT_CHANGE{677};
    // Changed type OverrideVertexColors from TArray<FColor> to FColorVertexBuffer *
    static constexpr ct OVERWRITE_VERTEX_COLORS_MEM_OPTIMIZED{678};
    // Changed the default usage to be SVB_LoadingAndVisibility for level streaming volumes.
    static constexpr ct STREAMINGVOLUME_USAGE_DEFAULT{679};
    // Added support to serialize clothing asset properties.
    static constexpr ct APEX_CLOTHING{680};
    // Added support to serialize destruction cached data
    static constexpr ct APEX_DESTRUCTION{681};
    // Added spotlight dominant shadow transition handling
    static constexpr ct SPOTLIGHT_DOMINANTSHADOW_TRANSITION{682};
    // Added common game type package object lists to GPCD
    static constexpr ct PREFIX_GAMETYPE_OBJECTS_IN_GPCD{683};
    // Added PMap forced object lists to GPCD
    static constexpr ct PMAP_FORCED_OBJECTS_IN_GPCD{684};
    // Added support for preshadows on translucency
    static constexpr ct TRANSLUCENT_PRESHADOWS{685};
    // Removed shadow volume support
    static constexpr ct REMOVED_SHADOW_VOLUMES{686};
    // Bulk serialize instance data
    static constexpr ct BULKSERIALIZE_INSTANCE_DATA{688};
    // Added TerrainVertexFactory TerrainLayerCoordinateOffset Parameter
    static constexpr ct ADDED_TERRAINLAYERCOORDINATEOFFSET_PARAM{689};
    // Added CachedPhysConvexBSPData in ULevel for Convex BSP
    static constexpr ct CONVEX_BSP{690};
    // Reduced ProbeMask in UState/FStateFrame to DWORD and removed IgnoreMask
    static constexpr ct REDUCED_PROBEMASK_REMOVED_IGNOREMASK{691};
    // Changed way material references are stored/handled for Matinee material parameter tracks
    static constexpr ct CHANGED_MATPARAMTRACK_MATERIAL_REFERENCES{693};
    // Added bone influence mapping option per bone break
    static constexpr ct ADDED_EXTRA_SKELMESH_VERTEX_INFLUENCE_CUSTOM_MAPPING{694};
    // Changed GDO lighting defaults to be cheap
    static constexpr ct CHANGED_GDO_LIGHTING_DEFAULTS2{696};
    // Half resolution scene and depth for DOF, Bloom, MotionBlur
    static constexpr ct HALFRESSCENEPOSTPROCESS{697};
    // Changed light shaft shaders
    static constexpr ct LIGHTSHAFT_SHADER_CHANGES2{698};
    // Exponential Height Fog
    static constexpr ct EXPONENTIAL_HEIGHT_FOG{699};
    // Added chunks/sections when swapping to a vertex influence using IWU_FullSwap
    static constexpr ct ADDED_CHUNKS_SECTIONS_VERTEX_INFLUENCE{700};
    // Half scene depth parameter got serialized
    static constexpr ct HALFSCENE_DEPTH_PARAM{705};
    // introduced VisualizeTexture shader
    static constexpr ct VISUALIZETEXTURE{706};
    // updated bink shader serialization
    static constexpr ct BINK_SHADER_SERIALIZATION_CHANGE{707};
    // Added RequiredBones array to extra vertex influence structure
    static constexpr ct ADDED_REQUIRED_BONES_VERTEX_INFLUENCE{708};
    // Added multiple UV channels to skeletal meshes
    static constexpr ct ADDED_MULTIPLE_UVS_TO_SKELETAL_MESH{709};
    // Added ability to render and import skeletal meshes with vertex colors
    static constexpr ct ADDED_SKELETAL_MESH_VERTEX_COLORS{710};
    // Removed SM2 support
    static constexpr ct REMOVED_SHADER_MODEL_2{711};
    // Removed terrain displacement mapping
    static constexpr ct TERRAIN_REMOVED_DISPLACEMENTS{713};
    // Added FStaticTerrainLayerWeightParameter
    static constexpr ct ADD_TERRAINLAYERWEIGHT_PARAMETERS{714};
    // Added usage specification to vertex influences
    static constexpr ct ADDED_USAGE_VERTEX_INFLUENCE{715};
    // Added support for camera offset particles
    static constexpr ct PARTICLE_ADDED_CAMERA_OFFSET{716};
    // Merged scalar parameters
    static constexpr ct COMBINED_SCALAR_PARAMETERS{717};
    // Added AngleBased SSAO option
    static constexpr ct ANGLEBASED_SSAO{718};
    // AngleBasedSSAO 4x4 dither pattern instead of 2x2
    static constexpr ct ANGLEBASED_SSAO_DITHER{719};
    // Resolution independent light shafts
    static constexpr ct RES_INDEPENDENT_LIGHTSHAFTS{720};
    // Lightmaps on GDOs
    static constexpr ct GDO_LIGHTMAPS{721};
    // MotionBlurSeperatePass
    static constexpr ct MOTIONBLUR_SEPERATE_PASS{722};
    // Explicit normal support for static meshes
    static constexpr ct STATIC_MESH_EXPLICIT_NORMALS{723};
    // Fix HalfRes MotionBlur&DOF issues
    static constexpr ct HALFRES_MOTIONBLURDOF{724};
    // Fix more HalfRes MotionBlur&DOF issues
    static constexpr ct HALFRES_MOTIONBLURDOF2{725};
    // Fix more HalfRes MotionBlur&DOF issues
    static constexpr ct HALFRES_MOTIONBLURDOF3{726};
    // Reverted HalfRes MotionBlur&DOF for now
    static constexpr ct HALFRES_MOTIONBLURDOF4{727};
    // Add parameters to LandscapeVertexFactory
    static constexpr ct LANDSCAPEVERTEXFACTORY_ADDPARAMS{728};
    // MotionBlurSeperatePass back in again
    static constexpr ct HALFRES_MOTIONBLURDOF5{729};
    // remove SeparateBloom option (Bloom/DOF radius)
    static constexpr ct REMOVED_SEPARATEBLOOM{730};
    // bump the version to prevent error message
    static constexpr ct REMOVED_SEPARATEBLOOM2{731};
    // Fixed GDO FLightmapRef handling
    static constexpr ct FIXED_GDO_LIGHTMAP_REFCOUNTING{732};
    // Precomputed Visibility
    static constexpr ct PRECOMPUTED_VISIBILITY{734};
    // sets the StartTime on MITVs to -1 when they were created with that var being transient
    static constexpr ct MITV_START_TIME_FIX_UP{735};
    // Add lightmap to LandscapeComponent
    static constexpr ct LANDSCAPECOMPONENT_LIGHTMAPS{737};
    // Non uniform precomputed visibility
    static constexpr ct NONUNIFORM_PRECOMPUTED_VISIBILITY{739};
    // Object based Motion Blur scale fix
    static constexpr ct IMPROVED_MOTIONBLUR2{740};
    // Object based Motion Blur scale fix
    static constexpr ct HITMASK_MIRRORING_SUPPORT{741};
    // Fixed RadialBlur look
    static constexpr ct RADIALBLUR_FIX{743};
    // Add Landscape vertex factory LodBias Parameter
    static constexpr ct LANDSCAPEVERTEXFACTORY_ADD_LODBIAS_PARAM{744};
    // Optimized AngleBasedSSAO, better quality
    static constexpr ct IMPROVED_ANGLEBASEDSSAO{746};
    // Optimized AngleBasedSSAO
    static constexpr ct IMPROVED_ANGLEBASEDSSAO2{747};
    // New character indirect lighting controls
    static constexpr ct CHARACTER_INDIRECT_CONTROLS{748};
    // Add force script defined ordering per class
    static constexpr ct FORCE_SCRIPT_DEFINED_ORDER_PER_CLASS{749};
    // Optimized SSAO SmartBlur making 2 pass
    static constexpr ct OPTIMIZEDSSAO{750};
    // Tonemapper now interprets negative colors as black
    static constexpr ct TONEMAPPERBEHAVIOR{751};
    // Motion blur not leaking colors outside of the object bound
    static constexpr ct MOTIONBLURANTILEAK{752};
    // One pass approximate lighting for translucency
    static constexpr ct ONEPASS_TRANSLUCENCY_LIGHTING{754};
    // Moved UField::SuperField to UStruct
    static constexpr ct MOVED_SUPERFIELD_TO_USTRUCT{756};
    // Refactor uber post processing now support image grain
    static constexpr ct ADDED_IMAGEGRAIN{757};
    // Added scale for ImageGrain and tone mapper
    static constexpr ct ADDED_SCALES{758};
    // Changed Tonemapper scale to be before tone mapping
    static constexpr ct ADDED_SCALES2{759};
    // Support AnimNodeSlot dynamic sequence node allocation on demand
    static constexpr ct ADDED_ANIMNODESLOTPOOL{760};
    // Optimized UAnimSequence storage
    static constexpr ct OPTIMIZED_ANIMSEQ{761};
    // removed Direction from cover reference
    static constexpr ct REMOVED_DIR_COVERREF{763};
    // Fixed GDO's getting lighting unbuilt when Undestroyed
    static constexpr ct GDO_LIGHTING_HANDLE_UNDESTROY{764};
    // Added option for per bone motion blur, made pow() for non PS3 platforms unclamped
    static constexpr ct PERBONEMOTIONBLUR{766};
    // Added async texture pre-allocation to level streaming
    static constexpr ct TEXTURE_PREALLOCATION{767};
    // Added property to specify bone to use for TRISORT_CustomLeftRight
    static constexpr ct ADDED_SKELETAL_MESH_SORTING_LEFTRIGHT_BONE{768};
    // Added new feature: SoftEdge MotionBlur
    static constexpr ct SOFTEDGEMOTIONBLUR{769};
    // Compact kDop trees for static meshes
    static constexpr ct COMPACTKDOPSTATICMESH{770};
    // Refactoring UberPostProcess, removed unused parameters
    static constexpr ct UBERPOST_REFACTOR2{773};
    // Added XY offset parameters to Landscape vertex factory
    static constexpr ct LANDSCAPEVERTEXFACTORY_ADD_XYOFFSET_PARAMS{774};
    // Fixed clamping of non tonemapped case
    static constexpr ct FIXCLAMP_NON_TONEMAP{775};
    // Update uberpostprocess with smaller DOF radius to not reach instruction limit on SM3
    static constexpr ct UBERPOSTPROCESS_UPDATE{776};
    // Clamped specular pow to prevent image artifacts (see comment in shader)
    static constexpr ct CLAMP_SPECULAR_POWER{777};
    // Adjusted experimental tonemapper
    static constexpr ct TONEMAPPER2ADJUST{778};
    // Replaced tonemapper checkbox by combobox
    static constexpr ct TONEMAPPER_ENUM{779};
    // Fix distortion effect wrong color leaking in
    static constexpr ct DISTORTIONEFFECT2{780};
    // Fixed translucent preshadow filtering
    static constexpr ct FIXED_TRANSLUCENT_SHADOW_FILTERING{783};
    // Added vfetch sprite and subuv particle support on 360
    static constexpr ct SPRITE_SUBUV_VFETCH_SUPPORT{784};
    // fixed warning with MotionBlurSkinning
    static constexpr ct MOTIONBLURSKINNING{787};
    // adjustable kernel for ReferenceDOF
    static constexpr ct POSTPROCESSUPDATE{788};
    // Added class group names for grouping in the editor
    static constexpr ct ADDED_CLASS_GROUPS{789};
    // Bloom after motionblur for better quality
    static constexpr ct BLOOM_AFTER_MOTIONBLUR{790};
    // MotionBlurSoftEdge fix bias on NV 7800 cards
    static constexpr ct IMPROVED_MOTIONBLUR6{792};
    // MotionBlur optimizations
    static constexpr ct IMPROVED_MOTIONBLUR7{793};
    // Removed unused parameter
    static constexpr ct REMOVE_MAXBONEINFLUENCE{794};
    // Fixed automatic shader versioning
    static constexpr ct FIXED_AUTO_SHADER_VERSIONING{796};
    // Added texture instances for non-static actors in ULevel::BuildStreamingData().
    static constexpr ct DYNAMICTEXTUREINSTANCES{797};
    // Moved Guids previously stored in CoverLink (with many dups) into ULevel
    static constexpr ct COVERGUIDREFS_IN_ULEVEL{798};
    // Fix content that lost the flag because of wrong serialization
    static constexpr ct COLORGRADING2{800};
    // Added code to preserve static mesh component override vertex colors when source verts change
    static constexpr ct PRESERVE_SMC_VERT_COLORS{801};
    // Added shadowing for image based reflections
    static constexpr ct IMAGE_REFLECTION_SHADOWING{802};
    // Added ability to keep degenerate triangles when building static mesh
    static constexpr ct KEEP_STATIC_MESH_DEGENERATES{804};
    // Added shader cache priority
    static constexpr ct SHADER_CACHE_PRIORITY{805};
    // Added support for 32 bit vertex indices on skeletal meshes
    static constexpr ct DWORD_SKELETAL_MESH_INDICES{806};
    // Introduced DepthOfFieldType
    static constexpr ct DEPTHOFFIELD_TYPE{807};
    // Fixed some serialization issues with 32 bit indices
    static constexpr ct DWORD_SKELETAL_MESH_INDICES_FIXUP{808};
    // Changed material parameter allocation for landscape
    static constexpr ct CHANGED_LANDSCAPE_MATERIAL_PARAMS{810};
    // fix blue rendering
    static constexpr ct INVALIDATE_SHADERCACHE1{812};
    // fixup estimate max particle counts
    static constexpr ct RECALCULATE_MAXACTIVEPARTICLE{813};
    // serialize raw data info for morph target
    static constexpr ct SERIALIZE_MORPHTARGETRAWVERTSINDICES{814};
    // fix specular on old terrain on consoles
    static constexpr ct TERRAIN_SPECULAR_FIX{815};
    // Changed ScenColor texture format
    static constexpr ct INVALIDATE_SHADERCACHE2{816};
    // Added support for VertexFactoryParameters in pixel shader
    static constexpr ct INVALIDATE_SHADERCACHE3{817};
    // Fixup empty emitter particle systems
    static constexpr ct PARTICLE_EMPTY_EMITTERS_FIXUP{818};
    // Renamed old actor groups to layers
    static constexpr ct RENAMED_GROUPS_TO_LAYERS{819};
    // Deprecated some doubly serialised data
    static constexpr ct DEPRECATE_DOUBLY_SERIALISED_SMC{820};
    // changed screendoor texture to be pixel perfect and 64x64
    static constexpr ct INVALIDATE_SHADERCACHE4{821};
    // Fixup the references to MobileGame package which no longer exists after the UDK/Mobile merge
    static constexpr ct FIXUP_MOBILEGAME_REFS{822};
    // Source mesh data is saved before modification.
    static constexpr ct STATIC_MESH_SOURCE_DATA_COPY{823};
    // Landscape Decal Factory
    static constexpr ct LANDSCAPEDECALVERTEXFACTORY{824};
    // Remove generic ActorFactory support from GDO, only support spawning rigid body
    static constexpr ct GDO_REMOVE_ACTORFACTORY{825};
    // Fix for static mesh components affected by a copy/paste bug with override vertex colors.
    static constexpr ct FIX_OVERRIDEVERTEXCOLORS_COPYPASTE{826};
    // Renamed MobileGame to SimpleGame
    static constexpr ct RENAME_MOBILEGAME_TO_SIMPLEGAME{827};
    // Fixup archetypes of distributions in auto-coverted seeded modules
    static constexpr ct FIXUP_SEEDED_MODULE_DISTRIBUTIONS{828};
    // Expose and store more mesh optimization settings via the editor.
    static constexpr ct STORE_MESH_OPTIMIZATION_SETTINGS{829};
    // Added extra editor data saved per foliage instance
    static constexpr ct FOLIAGE_INSTANCE_SAVE_EDITOR_DATA{830};
    // Removed unused lighting properties
    static constexpr ct REMOVE_UNUSED_LIGHTING_PROPERTIES{829};
    // Fixing up version as REMOVE_UNUSED_LIGHTING_PROPERTIES is less than FOLIAGE_INSTANCE_SAVE_EDITOR_DATA and not unique.
    static constexpr ct FIXED_UP_VERSION{831};
    // SphereMask material expression hardness was defined wrong
    static constexpr ct SPHEREMASK_HARDNESS{832};
    // Added UI data saved with InstancedFoliageActor
    static constexpr ct FOLIAGE_SAVE_UI_DATA{833};
    // Support simplification of skeletal meshes.
    static constexpr ct SKELETAL_MESH_SIMPLIFICATION{834};
    // Support physical materials on landscape.
    static constexpr ct LANDSCAPE_PHYS_MATERIALS{835};
    // Added support for compressed pixel shaders on Playstation 3
    static constexpr ct INVALIDATE_SHADERCACHE5{836};
    // SphereMask serialization fix
    static constexpr ct SPHEREMASK_HARDNESS1{837};
    // kdop edge case fix
    static constexpr ct KDOP_ONE_NODE_FIX{838};
    // Whether, or not, translation is included in animation sequences is now tracked
    static constexpr ct ANIM_SEQ_TRANSLATION_STATE{839};
    // SphereMask serialization fix
    static constexpr ct SPHEREMASK_HARDNESS2{840};
    // Crack-free displacement support for static and skeletal meshes.
    static constexpr ct CRACK_FREE_DISPLACEMENT_SUPPORT{841};
    // Fix crash when serializing bogus static mesh color vertex buffers.
    static constexpr ct FIX_BROKEN_COLOR_VERTEX_BUFFERS{842};
    // Cleaning up APEX destruction variables
    static constexpr ct CLEANUP_APEX_DESTRUCTION_VARIABLES{843};
    // Per-instance foliage selection and editing
    static constexpr ct FOLIAGE_INSTANCE_SELECTION{844};
    // WiiU support for compressed sounds
    static constexpr ct WIIU_COMPRESSED_SOUNDS{845};
    // Flash support for compressed sounds
    static constexpr ct FLASH_COMPRESSED_SOUNDS_DEPRECATED{846};
    // Fixups for foliage LOD
    static constexpr ct FOLIAGE_LOD{847};
    // Support for per-LOD lightmaps in InstancedStaticMeshComponents
    static constexpr ct INSTANCED_STATIC_MESH_PER_LOD_STATIC_LIGHTING{848};
    // Flash branch integration
    static constexpr ct FLASH_MOBILE_FEATURES_INTEGRATION{849};
    // Added Z offset to foliage
    static constexpr ct FOLIAGE_ADDED_Z_OFFSET{850};
    // Added cached compressed IPhone audio
    static constexpr ct IPHONE_COMPRESSED_SOUNDS{851};
    // Switched IPhone compressed sounds to MS-ADPCM, need to reconvert any converted sounds
    static constexpr ct IPHONE_COMPRESSED_SOUNDS_MS_ADPCM{852};
    // Fix for Material Blend Mode override
    static constexpr ct MATERIAL_BLEND_OVERRIDE{853};
    // THe proper version for flash audio after merge to main
    static constexpr ct FLASH_MERGE_TO_MAIN{854};
    // Renamed all mobile material parameters so the start with 'Mobile'
    static constexpr ct MOBILE_MATERIAL_PARAMETER_RENAME{855};
    // Allow decoupling particle image flipping from ScreenAlignment square
    static constexpr ct PARTICLE_SQUARE_IMAGE_FLIPPING{856};
    // A missed code fix in the flash merge was making flash textures not get saved
    static constexpr ct VERSION_NUMBER_FIX_FOR_FLASH_TEXTURES{857};
    // Replacing the SM2/SM3 material resource array with high/low quality level
    static constexpr ct ADDED_MATERIAL_QUALITY_LEVEL{858};
    // Tag mesh proxies as such.
    static constexpr ct TAG_MESH_PROXIES{859};
    // Put DBAVars to global vertex/pixel shader registers
    static constexpr ct REALD_DBAVARS_TO_SHADER_REGISTERS{860};
    // Changed Flash texture caching
    static constexpr ct FLASH_DXT5_TEXTURE_SUPPORT{861};
    // IPhone - stereo sounds decompress blocks as they are played
    static constexpr ct IPHONE_STEREO_STAYS_ADPCM_COMPRESSED{862};
    // Added additional settings to static and skeletal optimization structures (FStaticMeshOptimizationSettings & FSkeletalMeshOptimizationSettings )
    static constexpr ct ADDED_EXTRA_MESH_OPTIMIZATION_SETTINGS{863};
    // separate out ETC cooking from PVRTC cooking
    static constexpr ct ANDROID_ETC_SEPARATED{864};
    // Bug in compression where left channel was being overwritten by right channel
    static constexpr ct IPHONE_STEREO_ADPCM_COMPRRESION_BUG_FIX{865};
    // Added undo support to Substance
    static constexpr ct ALG_SBS_INPUT_INDEX{866};
    //-IPhone adpcm compression now has a variable block size based on the quality setting in SoundNodeWave
    static constexpr ct IPHONE_AUDIO_VARIABLE_BLOCK_SIZE_COMPRESSION{867};
    // -----<new versions can be added before this line>-------------------------------------------------

    // this needs to be the last line (see note below)
    static constexpr ct AUTOMATIC_VERSION_PLUS_ONE{IPHONE_AUDIO_VARIABLE_BLOCK_SIZE_COMPRESSION.discriminant() + 1};
    static constexpr ct AUTOMATIC_VERSION{AUTOMATIC_VERSION_PLUS_ONE.discriminant() - 1};

    static constexpr ct LegacyUE3Version{ANDROID_ETC_SEPARATED.discriminant()};
};

ENUM EUnrealEngineObjectLicenseeUEVersion {
    BEGIN_VARIANT(EUnrealEngineObjectLicenseeUEVersion, std::int32_t);
    DEFINE_VARIANT(raw) = 0;
    VARIANTS(EUnrealEngineObjectLicenseeUEVersion, VARIANT(raw));

    using ct = detail::VersionConstant<self_t, self_storage_t>;

    explicit EUnrealEngineObjectLicenseeUEVersion(self_storage_t number) : EUnrealEngineObjectLicenseeUEVersion(variant_raw{number}) {}

    [[nodiscard]] self_storage_t value() const noexcept {
        return std::get<VARIANT(raw)>(__impl_storage_t()).discriminator();
    }

    static constexpr ct LIC_NONE{0};
    // this needs to be the last line (see note below)
    static constexpr ct LIC_AUTOMATIC_VERSION_PLUS_ONE{LIC_NONE.discriminant() + 1};
    static constexpr ct LIC_AUTOMATIC_VERSION{LIC_AUTOMATIC_VERSION_PLUS_ONE.discriminant() - 1};
};

struct FPackageFileVersion {
    std::int32_t file_version_ue3{};
    std::int32_t file_version_ue4{};
    std::int32_t file_version_ue5{};

    constexpr FPackageFileVersion() noexcept = default;

    constexpr FPackageFileVersion(std::int32_t ue4, std::int32_t ue5) noexcept
        : FPackageFileVersion(EUnrealEngineObjectUE3Version::LegacyUE3Version.discriminant(),
                              ue4, ue5) {}

    constexpr FPackageFileVersion(std::int32_t ue3, std::int32_t ue4,
                                  std::int32_t ue5) noexcept
        : file_version_ue3(ue3), file_version_ue4(ue4), file_version_ue5(ue5) {}

    constexpr void reset() noexcept { *this = {}; }

    [[nodiscard]] static constexpr FPackageFileVersion create_ue3_version(
        std::int32_t version) noexcept {
        return {version, 0, 0};
    }

    [[nodiscard]] static constexpr FPackageFileVersion create_ue3_version(
        EUnrealEngineObjectUE3Version::ct version) noexcept {
        return create_ue3_version(version.discriminant());
    }

    [[nodiscard]] static constexpr FPackageFileVersion create_ue4_version(
        std::int32_t version) noexcept {
        return {version, 0};
    }

    [[nodiscard]] static constexpr FPackageFileVersion create_ue4_version(
        EUnrealEngineObjectUE4Version::ct version) noexcept {
        return create_ue4_version(version.discriminant());
    }

    [[nodiscard]] constexpr std::int32_t value() const noexcept {
        if (file_version_ue5 >= static_cast<std::int32_t>(
                EUnrealEngineObjectUE5Version::INITIAL_VERSION.discriminant())) {
            return file_version_ue5;
        }
        if (file_version_ue4 > EUnrealEngineObjectUE4Version::DETERMINE_BY_GAME.discriminant()) {
            return file_version_ue4;
        }
        return file_version_ue3;
    }

    constexpr void set_value(std::int32_t version) noexcept {
        if (version >= static_cast<std::int32_t>(
                EUnrealEngineObjectUE5Version::INITIAL_VERSION.discriminant())) {
            file_version_ue5 = version;
        } else if (version > EUnrealEngineObjectUE4Version::DETERMINE_BY_GAME.discriminant()) {
            file_version_ue4 = version;
        } else {
            file_version_ue3 = version;
        }
    }

    [[nodiscard]] constexpr bool is_compatible(const FPackageFileVersion& other) const noexcept {
        return file_version_ue3 >= other.file_version_ue3
            && file_version_ue4 >= other.file_version_ue4
            && file_version_ue5 >= other.file_version_ue5;
    }

    [[nodiscard]] constexpr bool operator==(const FPackageFileVersion&) const noexcept = default;

    [[nodiscard]] constexpr bool operator==(
        EUnrealEngineObjectUE3Version::ct version) const noexcept {
        return file_version_ue3 == version.discriminant();
    }

    [[nodiscard]] constexpr std::strong_ordering operator<=>(
        EUnrealEngineObjectUE3Version::ct version) const noexcept {
        return file_version_ue3 <=> version.discriminant();
    }

    [[nodiscard]] constexpr bool operator==(
        EUnrealEngineObjectUE4Version::ct version) const noexcept {
        return file_version_ue4 == version.discriminant();
    }

    [[nodiscard]] constexpr std::strong_ordering operator<=>(
        EUnrealEngineObjectUE4Version::ct version) const noexcept {
        return file_version_ue4 <=> version.discriminant();
    }

    [[nodiscard]] constexpr bool operator==(
        EUnrealEngineObjectUE5Version::ct version) const noexcept {
        return file_version_ue5 == static_cast<std::int32_t>(version.discriminant());
    }

    [[nodiscard]] constexpr std::strong_ordering operator<=>(
        EUnrealEngineObjectUE5Version::ct version) const noexcept {
        return file_version_ue5 <=> static_cast<std::int32_t>(version.discriminant());
    }

    [[nodiscard]] std::string to_string() const;
};

} // namespace modelparse::versions

template <>
struct std::hash<modelparse::versions::FPackageFileVersion> {
    std::size_t operator()(const modelparse::versions::FPackageFileVersion& version) const noexcept {
        std::size_t hash = 0;
        for (const auto part : {version.file_version_ue3, version.file_version_ue4,
                                version.file_version_ue5}) {
            hash ^= std::hash<std::int32_t>{}(part) + 0x9e3779b9u + (hash << 6) + (hash >> 2);
        }
        return hash;
    }
};
