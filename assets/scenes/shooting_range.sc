{
  "name": "ShootingRange",
  "camera": "MainPlayer",
  "activeCanvas": "MainCanvas",
  "objects": [
    {
      "name": "3DRoot",
      "children": [
        {
          "name": "MainPlayer",
          "type": "Player",
          "position": {
            "x": 0,
            "y": 1.2,
            "z": 5
          },
          "components": [
            {
              "type": "CameraComponent"
            },
            {
              "type": "PlayerControllerComponent"
            },
            {
              "type": "AudioListenerComponent"
            },
            {
              "type": "AudioComponent",
              "audio": [
                {
                  "name": "step",
                  "path": "audio/step.wav",
                  "volume": 1.0
                },
                {
                  "name": "jump",
                  "path": "audio/jump.wav",
                  "volume": 1.0
                }
              ]
            },
            {
              "type": "HealthComponent",
              "maxHealth": 100,
              "destroyOnDeath": false
            }
          ],
          "children": []
        },
        {
          "name": "Floor",
          "position": {
            "x": 0,
            "y": -0.5,
            "z": -2
          },
          "components": [
            {
              "type": "MeshComponent",
              "mesh": {
                "type": "box",
                "x": 16,
                "y": 1,
                "z": 24
              },
              "material": {
                "path": "materials/checker.mat",
                "params": {
                  "float3": [
                    {
                      "name": "color",
                      "value0": 1.1,
                      "value1": 1.1,
                      "value2": 1.1
                    }
                  ]
                }
              }
            },
            {
              "type": "PhysicsComponent",
              "collider": {
                "type": "box",
                "x": 16,
                "y": 1,
                "z": 24
              },
              "body": {
                "type": "static",
                "friction": 0.5
              }
            }
          ]
        },
        {
          "name": "Ceiling",
          "position": {
            "x": 0,
            "y": 6.5,
            "z": -2
          },
          "components": [
            {
              "type": "MeshComponent",
              "mesh": {
                "type": "box",
                "x": 16,
                "y": 1,
                "z": 24
              },
              "material": {
                "path": "materials/checker.mat",
                "params": {
                  "float3": [
                    {
                      "name": "color",
                      "value0": 2.2,
                      "value1": 2.2,
                      "value2": 2.3
                    }
                  ]
                }
              }
            },
            {
              "type": "PhysicsComponent",
              "collider": {
                "type": "box",
                "x": 16,
                "y": 1,
                "z": 24
              },
              "body": {
                "type": "static",
                "friction": 0.5
              }
            }
          ]
        },
        {
          "name": "FrontWall",
          "position": {
            "x": 0,
            "y": 3,
            "z": -14.5
          },
          "components": [
            {
              "type": "MeshComponent",
              "mesh": {
                "type": "box",
                "x": 18,
                "y": 8,
                "z": 1
              },
              "material": {
                "path": "materials/checker.mat",
                "params": {
                  "float3": [
                    {
                      "name": "color",
                      "value0": 1.6,
                      "value1": 1.6,
                      "value2": 1.7
                    }
                  ]
                }
              }
            },
            {
              "type": "PhysicsComponent",
              "collider": {
                "type": "box",
                "x": 18,
                "y": 8,
                "z": 1
              },
              "body": {
                "type": "static",
                "friction": 0.5
              }
            }
          ]
        },
        {
          "name": "BackWall",
          "position": {
            "x": 0,
            "y": 3,
            "z": 10.5
          },
          "components": [
            {
              "type": "MeshComponent",
              "mesh": {
                "type": "box",
                "x": 18,
                "y": 8,
                "z": 1
              },
              "material": {
                "path": "materials/checker.mat",
                "params": {
                  "float3": [
                    {
                      "name": "color",
                      "value0": 2.8,
                      "value1": 2.8,
                      "value2": 3.0
                    }
                  ]
                }
              }
            },
            {
              "type": "PhysicsComponent",
              "collider": {
                "type": "box",
                "x": 18,
                "y": 8,
                "z": 1
              },
              "body": {
                "type": "static",
                "friction": 0.5
              }
            }
          ]
        },
        {
          "name": "LeftWall",
          "position": {
            "x": -8.5,
            "y": 3,
            "z": -2
          },
          "components": [
            {
              "type": "MeshComponent",
              "mesh": {
                "type": "box",
                "x": 1,
                "y": 8,
                "z": 24
              },
              "material": {
                "path": "materials/checker.mat",
                "params": {
                  "float3": [
                    {
                      "name": "color",
                      "value0": 2.8,
                      "value1": 2.8,
                      "value2": 3.0
                    }
                  ]
                }
              }
            },
            {
              "type": "PhysicsComponent",
              "collider": {
                "type": "box",
                "x": 1,
                "y": 8,
                "z": 24
              },
              "body": {
                "type": "static",
                "friction": 0.5
              }
            }
          ]
        },
        {
          "name": "RightWall",
          "position": {
            "x": 8.5,
            "y": 3,
            "z": -2
          },
          "components": [
            {
              "type": "MeshComponent",
              "mesh": {
                "type": "box",
                "x": 1,
                "y": 8,
                "z": 24
              },
              "material": {
                "path": "materials/checker.mat",
                "params": {
                  "float3": [
                    {
                      "name": "color",
                      "value0": 2.8,
                      "value1": 2.8,
                      "value2": 3.0
                    }
                  ]
                }
              }
            },
            {
              "type": "PhysicsComponent",
              "collider": {
                "type": "box",
                "x": 1,
                "y": 8,
                "z": 24
              },
              "body": {
                "type": "static",
                "friction": 0.5
              }
            }
          ]
        },
        {
          "name": "Table",
          "position": {
            "x": 0,
            "y": 0.6,
            "z": 9.2
          },
          "components": [
            {
              "type": "MeshComponent",
              "mesh": {
                "type": "box",
                "x": 7,
                "y": 1.2,
                "z": 1.6
              },
              "material": {
                "path": "materials/checker.mat",
                "params": {
                  "float3": [
                    {
                      "name": "color",
                      "value0": 2.4,
                      "value1": 1.35,
                      "value2": 0.7
                    }
                  ]
                }
              }
            },
            {
              "type": "PhysicsComponent",
              "collider": {
                "type": "box",
                "x": 7,
                "y": 1.2,
                "z": 1.6
              },
              "body": {
                "type": "static",
                "friction": 0.5
              }
            }
          ]
        },
        {
          "name": "TableSten",
          "type": "Gun",
          "position": {
            "x": -1.2,
            "y": 1.45,
            "z": 9.1
          },
          "rotation": {
            "x": 0,
            "y": 0.7071068,
            "z": 0,
            "w": 0.7071068
          },
          "prefabPath": "scenes/prefabs/guns/sten_gun.prefab",
          "damage": 25,
          "minDamage": 15,
          "falloffStart": 15,
          "falloffEnd": 40,
          "range": 100,
          "force": 50,
          "fireRate": 550,
          "fireMode": "auto",
          "burstCount": 3,
          "burstDelay": 0.2,
          "hipSpread": 4.0,
          "aimSpread": 0.0,
          "recoilUp": 1.0,
          "recoilSide": 0.4,
          "reloadTime": 2.5,
          "aimTime": 0.2,
          "mobility": 1.0,
          "magazineSize": 32,
          "maxReserveAmmo": 128,
          "muzzlePosition": {
            "x": 0.317,
            "y": 0.03,
            "z": -1.21
          },
          "tracerMaterial": "materials/tracer.mat",
          "aimPosition": {
            "x": -0.317,
            "y": -0.216,
            "z": -1.0
          },
          "aimFov": 40,
          "bulletMesh": {
            "type": "sphere",
            "r": 0.05,
            "sectors": 8,
            "stacks": 8
          },
          "bulletMaterial": "materials/bullet.mat",
          "components": [
            {
              "type": "PhysicsComponent",
              "collider": {
                "type": "box",
                "x": 0.86,
                "y": 0.44,
                "z": 2.42
              },
              "body": {
                "type": "dynamic",
                "mass": 5,
                "friction": 0.8
              }
            },
            {
              "type": "InteractionComponent",
              "text": "Pick Up Sten"
            },
            {
              "type": "AudioComponent",
              "audio": [
                {
                  "name": "shoot",
                  "path": "audio/shoot.wav",
                  "volume": 3.0
                }
              ]
            }
          ],
          "children": [
            {
              "name": "Model",
              "type": "gltf",
              "path": "models/sten_gunmachine_carbine/scene.gltf",
              "position": {
                "x": 0.41,
                "y": -0.25,
                "z": 0.56
              },
              "scale": {
                "x": -1.0,
                "y": 1.0,
                "z": 1.0
              }
            }
          ]
        },
        {
          "name": "TablePistol",
          "type": "Gun",
          "position": {
            "x": 0.6,
            "y": 1.28,
            "z": 9.0
          },
          "rotation": {
            "x": 0.5,
            "y": 0.5,
            "z": 0.5,
            "w": 0.5
          },
          "prefabPath": "scenes/prefabs/guns/pistol.prefab",
          "damage": 35,
          "minDamage": 20,
          "falloffStart": 10,
          "falloffEnd": 30,
          "range": 100,
          "force": 50,
          "fireRate": 450,
          "fireMode": "semi",
          "hipSpread": 3.0,
          "aimSpread": 0.0,
          "recoilUp": 1.5,
          "recoilSide": 0.3,
          "reloadTime": 2.2,
          "aimTime": 0.15,
          "mobility": 1.1,
          "magazineSize": 12,
          "maxReserveAmmo": 48,
          "shootAnimation": "Pistol_Fire",
          "reloadAnimation": "Pistol_Reload",
          "muzzlePosition": {
            "x": 0,
            "y": 0.137,
            "z": -0.332
          },
          "tracerMaterial": "materials/tracer.mat",
          "aimPosition": {
            "x": 0,
            "y": -0.225,
            "z": -0.8
          },
          "aimFov": 45,
          "bulletMesh": {
            "type": "sphere",
            "r": 0.05,
            "sectors": 8,
            "stacks": 8
          },
          "bulletMaterial": "materials/bullet.mat",
          "components": [
            {
              "type": "PhysicsComponent",
              "collider": {
                "type": "box",
                "x": 0.142,
                "y": 0.45,
                "z": 0.663
              },
              "body": {
                "type": "dynamic",
                "mass": 5,
                "friction": 0.8
              }
            },
            {
              "type": "InteractionComponent",
              "text": "Pick Up Pistol"
            },
            {
              "type": "AudioComponent",
              "audio": [
                {
                  "name": "shoot",
                  "path": "audio/shoot.wav",
                  "volume": 3.0
                }
              ]
            }
          ],
          "children": [
            {
              "name": "Model",
              "type": "gltf",
              "path": "models/pistol_stylized_low_poly/scene.gltf",
              "position": {
                "x": -0.403,
                "y": 0.272,
                "z": 1.541
              },
              "rotation": {
                "x": 0,
                "y": 0.99965,
                "z": 0,
                "w": -0.02644
              }
            }
          ]
        },
        {
          "name": "TableSniperRifle",
          "type": "Gun",
          "position": {
            "x": -1.5,
            "y": 1.58,
            "z": 9.75
          },
          "rotation": {
            "x": 0,
            "y": 0.7071068,
            "z": 0,
            "w": 0.7071068
          },
          "prefabPath": "scenes/prefabs/guns/sniper_rifle.prefab",
          "damage": 100,
          "minDamage": 80,
          "falloffStart": 60,
          "falloffEnd": 120,
          "range": 200,
          "force": 150,
          "fireRate": 200,
          "fireMode": "manual",
          "cycleTime": 1.0,
          "hipSpread": 8.0,
          "aimSpread": 0.0,
          "recoilUp": 3.0,
          "recoilSide": 0.5,
          "reloadTime": 2.6,
          "aimTime": 0.3,
          "aimWhileCycling": false,
          "mobility": 0.85,
          "magazineSize": 5,
          "maxReserveAmmo": 25,
          "cycleAnimation": "bolt_slide",
          "holdPosition": {
            "x": 0.36,
            "y": -0.42,
            "z": -1.9
          },
          "muzzlePosition": {
            "x": 0,
            "y": 0.099,
            "z": -1.945
          },
          "tracerMaterial": "materials/tracer.mat",
          "hasScope": true,
          "aimPosition": {
            "x": 0,
            "y": -0.261,
            "z": -1.5
          },
          "aimFov": 15,
          "bulletMesh": {
            "type": "sphere",
            "r": 0.05,
            "sectors": 8,
            "stacks": 8
          },
          "bulletMaterial": "materials/bullet.mat",
          "components": [
            {
              "type": "PhysicsComponent",
              "collider": {
                "type": "box",
                "x": 0.2,
                "y": 0.74,
                "z": 3.89
              },
              "body": {
                "type": "dynamic",
                "mass": 5,
                "friction": 0.8
              }
            },
            {
              "type": "InteractionComponent",
              "text": "Pick Up Sniper Rifle"
            },
            {
              "type": "AudioComponent",
              "audio": [
                {
                  "name": "shoot",
                  "path": "audio/shoot.wav",
                  "volume": 3.0
                }
              ]
            }
          ],
          "children": [
            {
              "name": "Model",
              "type": "gltf",
              "path": "models/sniper_rifle_low-poly/scene.gltf",
              "position": {
                "x": 0,
                "y": -0.244,
                "z": 1.021
              },
              "scale": {
                "x": 0.44,
                "y": 0.44,
                "z": 0.44
              }
            }
          ]
        },
        {
          "name": "TableShotgun",
          "type": "Gun",
          "position": {
            "x": 2.0,
            "y": 1.31,
            "z": 9.68
          },
          "rotation": {
            "x": 0.5,
            "y": 0.5,
            "z": 0.5,
            "w": 0.5
          },
          "prefabPath": "scenes/prefabs/guns/shotgun.prefab",
          "pellets": 8,
          "damage": 18,
          "minDamage": 4,
          "falloffStart": 6,
          "falloffEnd": 20,
          "range": 50,
          "force": 15,
          "fireRate": 200,
          "fireMode": "manual",
          "cycleTime": 0.5,
          "hipSpread": 4.5,
          "aimSpread": 3.0,
          "recoilUp": 3.0,
          "recoilSide": 0.6,
          "reloadTime": 0.5,
          "loadsShells": true,
          "reloadStartTime": 0.25,
          "reloadEndTime": 0.3,
          "aimTime": 0.2,
          "aimWhileCycling": true,
          "mobility": 0.95,
          "magazineSize": 6,
          "maxReserveAmmo": 30,
          "reloadAnimation": "reload_shell",
          "cycleAnimation": "pump",
          "holdPosition": {
            "x": 0.5,
            "y": -0.48,
            "z": -1.9
          },
          "muzzlePosition": {
            "x": 0,
            "y": 0.225,
            "z": -1.442
          },
          "tracerMaterial": "materials/tracer.mat",
          "aimPosition": {
            "x": 0,
            "y": -0.313,
            "z": -1.4
          },
          "aimFov": 50,
          "bulletMesh": {
            "type": "sphere",
            "r": 0.03,
            "sectors": 8,
            "stacks": 8
          },
          "bulletMaterial": "materials/bullet.mat",
          "components": [
            {
              "type": "PhysicsComponent",
              "collider": {
                "type": "box",
                "x": 0.19,
                "y": 0.54,
                "z": 2.88
              },
              "body": {
                "type": "dynamic",
                "mass": 5,
                "friction": 0.8
              }
            },
            {
              "type": "InteractionComponent",
              "text": "Pick Up Shotgun"
            },
            {
              "type": "AudioComponent",
              "audio": [
                {
                  "name": "shoot",
                  "path": "audio/shoot.wav",
                  "volume": 3.0
                }
              ]
            }
          ],
          "children": [
            {
              "name": "Model",
              "type": "gltf",
              "path": "models/shotgun_low_poly/scene.gltf",
              "position": {
                "x": 0,
                "y": 0.225,
                "z": 0.082
              },
              "rotation": {
                "x": 0,
                "y": 0.7071068,
                "z": 0,
                "w": 0.7071068
              },
              "scale": {
                "x": 1.1,
                "y": 1.1,
                "z": 1.1
              }
            }
          ]
        },
        {
          "name": "TableGrenade",
          "type": "Grenade",
          "grenadeName": "FragGrenade",
          "position": {
            "x": 1.4,
            "y": 1.42,
            "z": 9.0
          },
          "components": [
            {
              "type": "PhysicsComponent",
              "collider": {
                "type": "capsule",
                "r": 0.14,
                "h": 0.12
              },
              "body": {
                "mass": 10,
                "friction": 0.1,
                "type": "dynamic"
              }
            },
            {
              "type": "InteractionComponent",
              "text": "Pick Up Frag"
            }
          ],
          "children": [
            {
              "name": "Model",
              "type": "gltf",
              "path": "models/grenade/scene.gltf",
              "position": {
                "x": 0,
                "y": -0.065,
                "z": 0
              },
              "scale": {
                "x": 0.0235,
                "y": 0.0235,
                "z": 0.0235
              }
            }
          ]
        },
        {
          "name": "Soldier",
          "position": {
            "x": -5.4,
            "y": 1.23,
            "z": 8.6
          },
          "rotation": {
            "x": 0,
            "y": 1,
            "z": 0,
            "w": 0
          },
          "components": [
            {
              "type": "PhysicsComponent",
              "collider": {
                "type": "capsule",
                "r": 0.45,
                "h": 1.56
              },
              "body": {
                "type": "static",
                "friction": 0.8
              }
            },
            {
              "type": "HealthComponent",
              "maxHealth": 100
            }
          ],
          "children": [
            {
              "name": "SoldierModel",
              "type": "gltf",
              "path": "models/low_poly_swat/swat.glb",
              "animation": "Idle_Gun",
              "position": {
                "x": 0,
                "y": -1.23,
                "z": 0
              },
              "scale": {
                "x": 1.35,
                "y": 1.35,
                "z": 1.35
              }
            }
          ]
        },
        {
          "name": "Crate1",
          "position": {
            "x": 4.9,
            "y": 0.61,
            "z": 8.9
          },
          "components": [
            {
              "type": "MeshComponent",
              "mesh": {
                "type": "box",
                "x": 1.2,
                "y": 1.2,
                "z": 1.2
              },
              "material": {
                "path": "materials/checker.mat",
                "params": {
                  "float3": [
                    {
                      "name": "color",
                      "value0": 2.4,
                      "value1": 1.7,
                      "value2": 0.7
                    }
                  ]
                }
              }
            },
            {
              "type": "PhysicsComponent",
              "collider": {
                "type": "box",
                "x": 1.2,
                "y": 1.2,
                "z": 1.2
              },
              "body": {
                "mass": 15,
                "friction": 0.5,
                "type": "dynamic"
              }
            }
          ]
        },
        {
          "name": "Crate2",
          "position": {
            "x": 6.4,
            "y": 0.61,
            "z": 8.9
          },
          "components": [
            {
              "type": "MeshComponent",
              "mesh": {
                "type": "box",
                "x": 1.2,
                "y": 1.2,
                "z": 1.2
              },
              "material": {
                "path": "materials/checker.mat",
                "params": {
                  "float3": [
                    {
                      "name": "color",
                      "value0": 2.4,
                      "value1": 1.7,
                      "value2": 0.7
                    }
                  ]
                }
              }
            },
            {
              "type": "PhysicsComponent",
              "collider": {
                "type": "box",
                "x": 1.2,
                "y": 1.2,
                "z": 1.2
              },
              "body": {
                "mass": 15,
                "friction": 0.5,
                "type": "dynamic"
              }
            }
          ]
        },
        {
          "name": "Crate3",
          "position": {
            "x": 5.65,
            "y": 1.83,
            "z": 8.9
          },
          "components": [
            {
              "type": "MeshComponent",
              "mesh": {
                "type": "box",
                "x": 1.2,
                "y": 1.2,
                "z": 1.2
              },
              "material": {
                "path": "materials/checker.mat",
                "params": {
                  "float3": [
                    {
                      "name": "color",
                      "value0": 2.4,
                      "value1": 1.7,
                      "value2": 0.7
                    }
                  ]
                }
              }
            },
            {
              "type": "PhysicsComponent",
              "collider": {
                "type": "box",
                "x": 1.2,
                "y": 1.2,
                "z": 1.2
              },
              "body": {
                "mass": 15,
                "friction": 0.5,
                "type": "dynamic"
              }
            }
          ]
        },
        {
          "name": "Sphere",
          "position": {
            "x": 0,
            "y": 0.76,
            "z": -4
          },
          "components": [
            {
              "type": "MeshComponent",
              "mesh": {
                "type": "sphere",
                "r": 0.75
              },
              "material": {
                "path": "materials/checker.mat",
                "params": {
                  "float3": [
                    {
                      "name": "color",
                      "value0": 0.0,
                      "value1": 1.0,
                      "value2": 0.0
                    }
                  ]
                }
              }
            },
            {
              "type": "PhysicsComponent",
              "collider": {
                "type": "sphere",
                "r": 0.75
              },
              "body": {
                "mass": 15,
                "friction": 0.5,
                "type": "dynamic"
              }
            }
          ]
        },
        {
          "name": "ShootingTarget1",
          "position": {
            "x": -6,
            "y": 0,
            "z": -13.8
          },
          "children": [
            {
              "name": "Model",
              "type": "gltf",
              "path": "models/shooting_range_target/scene.gltf",
              "scale": {
                "x": 0.4,
                "y": 0.4,
                "z": 0.4
              }
            },
            {
              "name": "TargetHead",
              "position": {
                "x": -0.01,
                "y": 2.31,
                "z": -0.06
              },
              "components": [
                {
                  "type": "PhysicsComponent",
                  "collider": {
                    "type": "box",
                    "x": 0.32,
                    "y": 0.46,
                    "z": 0.1
                  },
                  "body": {
                    "type": "static"
                  }
                }
              ]
            },
            {
              "name": "TargetShoulders",
              "position": {
                "x": -0.05,
                "y": 1.87,
                "z": -0.06
              },
              "components": [
                {
                  "type": "PhysicsComponent",
                  "collider": {
                    "type": "box",
                    "x": 0.84,
                    "y": 0.42,
                    "z": 0.1
                  },
                  "body": {
                    "type": "static"
                  }
                }
              ]
            },
            {
              "name": "TargetBody",
              "position": {
                "x": 0,
                "y": 1.27,
                "z": -0.06
              },
              "components": [
                {
                  "type": "PhysicsComponent",
                  "collider": {
                    "type": "box",
                    "x": 0.62,
                    "y": 0.78,
                    "z": 0.1
                  },
                  "body": {
                    "type": "static"
                  }
                }
              ]
            }
          ]
        },
        {
          "name": "ShootingTarget2",
          "position": {
            "x": -3,
            "y": 0,
            "z": -13.8
          },
          "children": [
            {
              "name": "Model",
              "type": "gltf",
              "path": "models/shooting_range_target/scene.gltf",
              "scale": {
                "x": 0.4,
                "y": 0.4,
                "z": 0.4
              }
            },
            {
              "name": "TargetHead",
              "position": {
                "x": -0.01,
                "y": 2.31,
                "z": -0.06
              },
              "components": [
                {
                  "type": "PhysicsComponent",
                  "collider": {
                    "type": "box",
                    "x": 0.32,
                    "y": 0.46,
                    "z": 0.1
                  },
                  "body": {
                    "type": "static"
                  }
                }
              ]
            },
            {
              "name": "TargetShoulders",
              "position": {
                "x": -0.05,
                "y": 1.87,
                "z": -0.06
              },
              "components": [
                {
                  "type": "PhysicsComponent",
                  "collider": {
                    "type": "box",
                    "x": 0.84,
                    "y": 0.42,
                    "z": 0.1
                  },
                  "body": {
                    "type": "static"
                  }
                }
              ]
            },
            {
              "name": "TargetBody",
              "position": {
                "x": 0,
                "y": 1.27,
                "z": -0.06
              },
              "components": [
                {
                  "type": "PhysicsComponent",
                  "collider": {
                    "type": "box",
                    "x": 0.62,
                    "y": 0.78,
                    "z": 0.1
                  },
                  "body": {
                    "type": "static"
                  }
                }
              ]
            }
          ]
        },
        {
          "name": "ShootingTarget3",
          "position": {
            "x": 0,
            "y": 0,
            "z": -13.8
          },
          "children": [
            {
              "name": "Model",
              "type": "gltf",
              "path": "models/shooting_range_target/scene.gltf",
              "scale": {
                "x": 0.4,
                "y": 0.4,
                "z": 0.4
              }
            },
            {
              "name": "TargetHead",
              "position": {
                "x": -0.01,
                "y": 2.31,
                "z": -0.06
              },
              "components": [
                {
                  "type": "PhysicsComponent",
                  "collider": {
                    "type": "box",
                    "x": 0.32,
                    "y": 0.46,
                    "z": 0.1
                  },
                  "body": {
                    "type": "static"
                  }
                }
              ]
            },
            {
              "name": "TargetShoulders",
              "position": {
                "x": -0.05,
                "y": 1.87,
                "z": -0.06
              },
              "components": [
                {
                  "type": "PhysicsComponent",
                  "collider": {
                    "type": "box",
                    "x": 0.84,
                    "y": 0.42,
                    "z": 0.1
                  },
                  "body": {
                    "type": "static"
                  }
                }
              ]
            },
            {
              "name": "TargetBody",
              "position": {
                "x": 0,
                "y": 1.27,
                "z": -0.06
              },
              "components": [
                {
                  "type": "PhysicsComponent",
                  "collider": {
                    "type": "box",
                    "x": 0.62,
                    "y": 0.78,
                    "z": 0.1
                  },
                  "body": {
                    "type": "static"
                  }
                }
              ]
            }
          ]
        },
        {
          "name": "ShootingTarget4",
          "position": {
            "x": 3,
            "y": 0,
            "z": -13.8
          },
          "children": [
            {
              "name": "Model",
              "type": "gltf",
              "path": "models/shooting_range_target/scene.gltf",
              "scale": {
                "x": 0.4,
                "y": 0.4,
                "z": 0.4
              }
            },
            {
              "name": "TargetHead",
              "position": {
                "x": -0.01,
                "y": 2.31,
                "z": -0.06
              },
              "components": [
                {
                  "type": "PhysicsComponent",
                  "collider": {
                    "type": "box",
                    "x": 0.32,
                    "y": 0.46,
                    "z": 0.1
                  },
                  "body": {
                    "type": "static"
                  }
                }
              ]
            },
            {
              "name": "TargetShoulders",
              "position": {
                "x": -0.05,
                "y": 1.87,
                "z": -0.06
              },
              "components": [
                {
                  "type": "PhysicsComponent",
                  "collider": {
                    "type": "box",
                    "x": 0.84,
                    "y": 0.42,
                    "z": 0.1
                  },
                  "body": {
                    "type": "static"
                  }
                }
              ]
            },
            {
              "name": "TargetBody",
              "position": {
                "x": 0,
                "y": 1.27,
                "z": -0.06
              },
              "components": [
                {
                  "type": "PhysicsComponent",
                  "collider": {
                    "type": "box",
                    "x": 0.62,
                    "y": 0.78,
                    "z": 0.1
                  },
                  "body": {
                    "type": "static"
                  }
                }
              ]
            }
          ]
        },
        {
          "name": "ShootingTarget5",
          "position": {
            "x": 6,
            "y": 0,
            "z": -13.8
          },
          "children": [
            {
              "name": "Model",
              "type": "gltf",
              "path": "models/shooting_range_target/scene.gltf",
              "scale": {
                "x": 0.4,
                "y": 0.4,
                "z": 0.4
              }
            },
            {
              "name": "TargetHead",
              "position": {
                "x": -0.01,
                "y": 2.31,
                "z": -0.06
              },
              "components": [
                {
                  "type": "PhysicsComponent",
                  "collider": {
                    "type": "box",
                    "x": 0.32,
                    "y": 0.46,
                    "z": 0.1
                  },
                  "body": {
                    "type": "static"
                  }
                }
              ]
            },
            {
              "name": "TargetShoulders",
              "position": {
                "x": -0.05,
                "y": 1.87,
                "z": -0.06
              },
              "components": [
                {
                  "type": "PhysicsComponent",
                  "collider": {
                    "type": "box",
                    "x": 0.84,
                    "y": 0.42,
                    "z": 0.1
                  },
                  "body": {
                    "type": "static"
                  }
                }
              ]
            },
            {
              "name": "TargetBody",
              "position": {
                "x": 0,
                "y": 1.27,
                "z": -0.06
              },
              "components": [
                {
                  "type": "PhysicsComponent",
                  "collider": {
                    "type": "box",
                    "x": 0.62,
                    "y": 0.78,
                    "z": 0.1
                  },
                  "body": {
                    "type": "static"
                  }
                }
              ]
            }
          ]
        },
        {
          "name": "Light",
          "position": {
            "x": 0,
            "y": 8,
            "z": 5
          },
          "components": [
            {
              "type": "LightComponent",
              "color": {
                "r": 1,
                "g": 1,
                "b": 1
              }
            }
          ]
        },
        {
          "name": "HUD",
          "components": [
            {
              "type": "CanvasComponent"
            },
            {
              "type": "RectTransformComponent",
              "anchor": {
                "x": 0.5,
                "y": 0.5
              },
              "pivot": {
                "x": 0,
                "y": 0
              }
            }
          ],
          "children": [
            {
              "name": "ScopeOverlay",
              "components": [
                {
                  "type": "ScopeOverlay"
                }
              ]
            },
            {
              "name": "InteractPrompt",
              "position": {
                "x": 0,
                "y": -60,
                "z": 0
              },
              "components": [
                {
                  "type": "TextComponent",
                  "text": "",
                  "font": {
                    "path": "fonts/OperationNapalm-Regular.ttf",
                    "size": 24
                  },
                  "color": {
                    "r": 1,
                    "g": 1,
                    "b": 1,
                    "a": 1
                  }
                },
                {
                  "type": "RectTransformComponent",
                  "anchor": {
                    "x": 0.5,
                    "y": 0.5
                  },
                  "pivot": {
                    "x": 0.5,
                    "y": 0.5
                  }
                }
              ]
            }
          ]
        },
        {
          "name": "AmmoHUD",
          "components": [
            {
              "type": "CanvasComponent"
            },
            {
              "type": "RectTransformComponent",
              "anchor": {
                "x": 1.0,
                "y": 0.0
              },
              "pivot": {
                "x": 0,
                "y": 0
              }
            }
          ],
          "children": [
            {
              "name": "AmmoText",
              "position": {
                "x": -40,
                "y": 40,
                "z": 0
              },
              "components": [
                {
                  "type": "TextComponent",
                  "text": "",
                  "font": {
                    "path": "fonts/OperationNapalm-Regular.ttf",
                    "size": 36
                  },
                  "color": {
                    "r": 1,
                    "g": 1,
                    "b": 1,
                    "a": 1
                  }
                },
                {
                  "type": "RectTransformComponent",
                  "anchor": {
                    "x": 0.5,
                    "y": 0.5
                  },
                  "pivot": {
                    "x": 1.0,
                    "y": 0.0
                  }
                }
              ]
            }
          ]
        }
      ]
    },
    {
      "name": "MainCanvas",
      "components": [
        {
          "type": "CanvasComponent"
        },
        {
          "type": "RectTransformComponent",
          "anchor": {
            "x": 0.5,
            "y": 0.5
          },
          "pivot": {
            "x": 0,
            "y": 0
          }
        }
      ],
      "children": [
        {
          "name": "PlayButton",
          "position": {
            "x": 0,
            "y": 50,
            "z": 0
          },
          "components": [
            {
              "type": "ButtonComponent"
            },
            {
              "type": "RectTransformComponent",
              "anchor": {
                "x": 0.5,
                "y": 0.5
              },
              "pivot": {
                "x": 0.5,
                "y": 0.5
              },
              "size": {
                "x": 150,
                "y": 50
              }
            }
          ],
          "children": [
            {
              "name": "Text",
              "components": [
                {
                  "type": "TextComponent",
                  "text": "Play",
                  "font": {
                    "path": "fonts/OperationNapalm-Regular.ttf",
                    "size": 24
                  },
                  "color": {
                    "r": 0,
                    "g": 0,
                    "b": 0,
                    "a": 1
                  }
                },
                {
                  "type": "RectTransformComponent",
                  "anchor": {
                    "x": 0.5,
                    "y": 0.5
                  },
                  "pivot": {
                    "x": 0.5,
                    "y": 0.5
                  }
                }
              ]
            }
          ]
        },
        {
          "name": "QuitButton",
          "position": {
            "x": 0,
            "y": -50,
            "z": 0
          },
          "components": [
            {
              "type": "ButtonComponent"
            },
            {
              "type": "RectTransformComponent",
              "anchor": {
                "x": 0.5,
                "y": 0.5
              },
              "pivot": {
                "x": 0.5,
                "y": 0.5
              },
              "size": {
                "x": 150,
                "y": 50
              }
            }
          ],
          "children": [
            {
              "name": "Text",
              "components": [
                {
                  "type": "TextComponent",
                  "text": "Quit",
                  "font": {
                    "path": "fonts/OperationNapalm-Regular.ttf",
                    "size": 24
                  },
                  "color": {
                    "r": 0,
                    "g": 0,
                    "b": 0,
                    "a": 1
                  }
                },
                {
                  "type": "RectTransformComponent",
                  "anchor": {
                    "x": 0.5,
                    "y": 0.5
                  },
                  "pivot": {
                    "x": 0.5,
                    "y": 0.5
                  }
                }
              ]
            }
          ]
        }
      ]
    }
  ]
}
