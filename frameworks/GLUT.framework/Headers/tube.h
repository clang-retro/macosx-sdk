/*
 * tube.h: GLE, the tubing and extrusion library that GLUT.framework
 * includes. GLE draws a 2D contour swept along a 3D path: cylinders,
 * cones, extrusions with twist or affine change, spirals, lathes,
 * helicoids, toroids and screws.
 *
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GLE documentation and from the names that
 * GLUT.framework exports.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef __TUBE_H__
#define __TUBE_H__

#ifdef __cplusplus
extern "C" {
#endif

/* The join styles (gleSetJoinStyle). */
#define TUBE_JN_RAW 0x1
#define TUBE_JN_ANGLE 0x2
#define TUBE_JN_CUT 0x3
#define TUBE_JN_ROUND 0x4
#define TUBE_JN_MASK 0xf
#define TUBE_JN_CAP 0x10

/* The normal vector styles. */
#define TUBE_NORM_FACET 0x100
#define TUBE_NORM_EDGE 0x200
#define TUBE_NORM_PATH_EDGE 0x400
#define TUBE_NORM_MASK 0xf00

/* The contour is closed. */
#define TUBE_CONTOUR_CLOSED 0x1000

/* The texture mapping modes (gleTextureMode). */
#define GLE_TEXTURE_ENABLE 0x10000
#define GLE_TEXTURE_STYLE_MASK 0xff
#define GLE_TEXTURE_VERTEX_FLAT 1
#define GLE_TEXTURE_NORMAL_FLAT 2
#define GLE_TEXTURE_VERTEX_CYL 3
#define GLE_TEXTURE_NORMAL_CYL 4
#define GLE_TEXTURE_VERTEX_SPH 5
#define GLE_TEXTURE_NORMAL_SPH 6
#define GLE_TEXTURE_VERTEX_MODEL_FLAT 7
#define GLE_TEXTURE_NORMAL_MODEL_FLAT 8
#define GLE_TEXTURE_VERTEX_MODEL_CYL 9
#define GLE_TEXTURE_NORMAL_MODEL_CYL 10
#define GLE_TEXTURE_VERTEX_MODEL_SPH 11
#define GLE_TEXTURE_NORMAL_MODEL_SPH 12

typedef double gleDouble;
typedef gleDouble gleAffine[2][3];

/* The join style and the number of facets around a cylinder or cone. */
extern int gleGetJoinStyle(void);
extern void gleSetJoinStyle(int style);
extern int gleGetNumSlices(void);
extern void gleSetNumSlices(int slices);
extern void gleTextureMode(int mode);

/* Cylinders and cones along a path of NPOINTS points. */
extern void glePolyCylinder(int npoints, gleDouble point_array[][3], float color_array[][3],
                            gleDouble radius);
extern void glePolyCone(int npoints, gleDouble point_array[][3], float color_array[][3],
                        gleDouble radius_array[]);

/* A contour of NCP points (with its normals) swept along a path. */
extern void gleExtrusion(int ncp, gleDouble contour[][2], gleDouble cont_normal[][2],
                         gleDouble up[3], int npoints, gleDouble point_array[][3],
                         float color_array[][3]);
extern void gleTwistExtrusion(int ncp, gleDouble contour[][2], gleDouble cont_normal[][2],
                              gleDouble up[3], int npoints, gleDouble point_array[][3],
                              float color_array[][3], gleDouble twist_array[]);
extern void gleSuperExtrusion(int ncp, gleDouble contour[][2], gleDouble cont_normal[][2],
                              gleDouble up[3], int npoints, gleDouble point_array[][3],
                              float color_array[][3], gleDouble xform_array[][2][3]);

/* A contour swept along a helix, with an affine change. */
extern void gleSpiral(int ncp, gleDouble contour[][2], gleDouble cont_normal[][2],
                      gleDouble up[3], gleDouble startRadius, gleDouble drdTheta,
                      gleDouble startZ, gleDouble dzdTheta, gleDouble startXform[2][3],
                      gleDouble dXformdTheta[2][3], gleDouble startTheta, gleDouble sweepTheta);
extern void gleLathe(int ncp, gleDouble contour[][2], gleDouble cont_normal[][2],
                     gleDouble up[3], gleDouble startRadius, gleDouble drdTheta,
                     gleDouble startZ, gleDouble dzdTheta, gleDouble startXform[2][3],
                     gleDouble dXformdTheta[2][3], gleDouble startTheta, gleDouble sweepTheta);

/* A circle swept along a helix. */
extern void gleHelicoid(gleDouble rToroid, gleDouble startRadius, gleDouble drdTheta,
                        gleDouble startZ, gleDouble dzdTheta, gleDouble startXform[2][3],
                        gleDouble dXformdTheta[2][3], gleDouble startTheta, gleDouble sweepTheta);
extern void gleToroid(gleDouble rToroid, gleDouble startRadius, gleDouble drdTheta,
                      gleDouble startZ, gleDouble dzdTheta, gleDouble startXform[2][3],
                      gleDouble dXformdTheta[2][3], gleDouble startTheta, gleDouble sweepTheta);

/* A contour swept along a straight line with a twist. */
extern void gleScrew(int ncp, gleDouble contour[][2], gleDouble cont_normal[][2],
                     gleDouble up[3], gleDouble startz, gleDouble endz, gleDouble twist);

#ifdef __cplusplus
}
#endif

#endif /* __TUBE_H__ */
