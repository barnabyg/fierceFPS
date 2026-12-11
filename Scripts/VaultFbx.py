"""Legacy FBX settings for combined, vertex-painted static meshes."""

import unreal as u


def static_mesh_options():
    opts = u.FbxImportUI()
    opts.static_mesh_import_data.vertex_color_import_option = (
        u.VertexColorImportOption.REPLACE
    )
    opts.import_mesh = True
    opts.import_as_skeletal = False
    opts.import_materials = False
    opts.import_textures = False
    opts.automated_import_should_detect_type = False
    opts.mesh_type_to_import = u.FBXImportType.FBXIT_STATIC_MESH
    opts.static_mesh_import_data.combine_meshes = True
    opts.static_mesh_import_data.auto_generate_collision = False
    opts.static_mesh_import_data.generate_lightmap_u_vs = False
    return opts
