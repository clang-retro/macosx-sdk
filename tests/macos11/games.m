/*
 * games.m: use the clean-room headers of simd, Model I/O, Natural
 * Language, Vision, Core Image, SpriteKit and GameplayKit of the macOS
 * 11 sysroot. The program makes a small scene, a mesh, a state machine
 * and some requests, and prints a short report.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#import <ModelIO/ModelIO.h>
#import <MetalKit/MetalKit.h>
#import <NaturalLanguage/NaturalLanguage.h>
#import <Vision/Vision.h>
#import <CoreImage/CoreImage.h>
#import <SpriteKit/SpriteKit.h>
#import <GameplayKit/GameplayKit.h>
#include <simd/simd.h>
#include <stdio.h>

/* The first state of the state machine. It can go to Running. */
@interface Idle : GKState
@end

/* The second state of the state machine. */
@interface Running : GKState
@end

@implementation Idle
/* Allow only the Running state after this state. */
- (BOOL)isValidNextState:(Class)stateClass
{
	return stateClass == [Running class];
}
@end

@implementation Running
@end

/* A scene that moves its sprite at each frame. */
@interface Board : SKScene <SKPhysicsContactDelegate>
@end

@implementation Board
/* Add a sprite with a physics body when the view shows the scene. */
- (void)didMoveToView:(SKView *)view
{
	(void)view;
	SKSpriteNode *s = [SKSpriteNode spriteNodeWithColor:[SKColor redColor] size:CGSizeMake(8, 8)];
	s.physicsBody = [SKPhysicsBody bodyWithRectangleOfSize:s.size];
	s.physicsBody.velocity = CGVectorMake(1, 0);
	[s runAction:[SKAction repeatActionForever:[SKAction rotateByAngle:1 duration:1]]];
	[self addChild:s];
	self.physicsWorld.contactDelegate = self;
}
/* Print the point of each new contact. */
- (void)didBeginContact:(SKPhysicsContact *)contact
{
	printf("contact %.1f %.1f\n", contact.contactPoint.x, contact.contactPoint.y);
}
@end

/* Transform a point with a rotation matrix; return its length. */
static float check_simd(void)
{
	simd_float3x3 m = matrix_identity_float3x3;
	simd_float3 p = simd_mul(m, simd_make_float3(3, 4, 0));
	return simd_length(p);
}

/* Make a box mesh and a Metal vertex descriptor for it. */
static NSUInteger check_mesh(void)
{
	MDLMesh *box = [[MDLMesh alloc] initBoxWithExtent:(vector_float3){ 1, 1, 1 }
	    segments:(vector_uint3){ 1, 1, 1 } inwardNormals:NO
	    geometryType:MDLGeometryTypeTriangles allocator:nil];
	MTLVertexDescriptor *vd = MTKMetalVertexDescriptorFromModelIO(box.vertexDescriptor);
	(void)vd;
	return box.vertexCount;
}

/* Tag the words of a sentence and find its language. */
static void check_language(void)
{
	NSString *text = @"The quick brown fox jumps over the lazy dog.";
	printf("language %s\n", [NLLanguageRecognizer dominantLanguageForString:text].UTF8String);
	NLTagger *tagger = [[NLTagger alloc] initWithTagSchemes:@[ NLTagSchemeLexicalClass ]];
	tagger.string = text;
	[tagger enumerateTagsInRange:NSMakeRange(0, text.length) unit:NLTokenUnitWord
	    scheme:NLTagSchemeLexicalClass options:NLTaggerOmitWhitespace
	    usingBlock:^(NLTag tag, NSRange range, BOOL *stop) {
		(void)stop;
		printf("%s %s\n", [text substringWithRange:range].UTF8String, tag.UTF8String);
	}];
}

/* Find the faces in a one-color image. */
static void check_vision(void)
{
	CIImage *image = [[CIImage imageWithColor:[CIColor colorWithRed:1 green:1 blue:1]]
	    imageByCroppingToRect:CGRectMake(0, 0, 64, 64)];
	image = [image imageByApplyingCGOrientation:kCGImagePropertyOrientationUp];
	VNDetectFaceRectanglesRequest *faces = [[VNDetectFaceRectanglesRequest alloc]
	    initWithCompletionHandler:^(VNRequest *request, NSError *error) {
		(void)error;
		printf("faces %lu\n", (unsigned long)request.results.count);
	}];
	VNImageRequestHandler *handler = [[VNImageRequestHandler alloc] initWithCIImage:image
	    orientation:kCGImagePropertyOrientationUp options:@{}];
	[handler performRequests:@[ faces ] error:NULL];
	CIDetector *qr = [CIDetector detectorOfType:CIDetectorTypeQRCode context:[CIContext context]
	    options:nil];
	printf("qr codes %lu\n", (unsigned long)[qr featuresInImage:image].count);
}

int main(void)
{
	@autoreleasepool {
		GKStateMachine *machine = [GKStateMachine stateMachineWithStates:@[ [Idle state],
		    [Running state] ]];
		[machine enterState:[Idle class]];
		printf("can run %d\n", [machine canEnterState:[Running class]]);
		GKRandomDistribution *die = [GKRandomDistribution d6];
		printf("die %ld\n", (long)[die nextInt]);
		GKGridGraph *grid = [GKGridGraph graphFromGridStartingAt:(vector_int2){ 0, 0 }
		    width:4 height:4 diagonalsAllowed:NO];
		NSArray *path = [grid findPathFromNode:[grid nodeAtGridPosition:(vector_int2){ 0, 0 }]
		    toNode:[grid nodeAtGridPosition:(vector_int2){ 3, 3 }]];
		printf("path %lu, simd %.1f, mesh %lu\n", (unsigned long)path.count, check_simd(),
		    (unsigned long)check_mesh());
		Board *board = [Board sceneWithSize:CGSizeMake(64, 64)];
		SKView *view = [[SKView alloc] initWithFrame:NSMakeRect(0, 0, 64, 64)];
		[view presentScene:board];
		check_language();
		check_vision();
	}
	return 0;
}
